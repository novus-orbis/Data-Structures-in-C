#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "data_structure_error.h"

typedef enum {
    BUCKET_EMPTY,
    BUCKET_OCCUPIED,
    BUCKET_TOMBSTONE
} BucketState;

typedef struct {
    void* key;
    void* value;
    uint64_t hash;
    BucketState state;
} Bucket;

static DataStructureError Bucket_init(Bucket* bucket, size_t key_size, size_t value_size) {
    if (bucket == NULL || key_size == 0 || value_size == 0) {
        return DS_ERROR_INVALID_ARG;
    }

    bucket->key = malloc(key_size);
    if (bucket->key == NULL) {
        return DS_ERROR_MALLOC_FAIL;
    }

    bucket->value = malloc(value_size);
    if (bucket->value == NULL) {
        free(bucket->key);
        return DS_ERROR_MALLOC_FAIL;
    }

    bucket->hash = 0;
    bucket->state = BUCKET_EMPTY;

    return DS_OKAY;
}

static DataStructureError Bucket_free(Bucket* bucket) {
    if (bucket == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    free(bucket->key);
    free(bucket->value);
    bucket->key = NULL;
    bucket->value = NULL;
    bucket->hash = 0;
    bucket->state = BUCKET_EMPTY;

    return DS_OKAY;
}

typedef uint64_t (*Hash)(const void*);
typedef bool (*Equals)(const void*, const void*);

typedef struct {
    Bucket* buckets;
    size_t capacity;
    size_t size;
    size_t key_size;
    size_t value_size;
    Hash hash;
    Equals equals;
} HashTable;

static DataStructureError HashTable_init(HashTable* table, size_t key_size, size_t value_size,
                                         Hash hash, Equals equals) {
    if (table == NULL || key_size == 0 || value_size == 0 || hash == NULL || equals == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    table->buckets = NULL;
    table->capacity = 0;
    table->size = 0;
    table->key_size = key_size;
    table->value_size = value_size;
    table->hash = hash;
    table->equals = equals;

    return DS_OKAY;
}

static DataStructureError HashTable_free(HashTable* table) {
    if (table == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    for (size_t i = 0; i < table->capacity; ++i) {
        Bucket_free(&table->buckets[i]);
    }

    free(table->buckets);
    table->buckets = NULL;
    table->capacity = 0;
    table->size = 0;
    table->hash = NULL;
    table->equals = NULL;

    return DS_OKAY;
}

static Bucket* HashTable_find_bucket(Bucket* buckets, size_t capacity, const void* key, uint64_t hash, Equals equals) {
    size_t i = hash % capacity;
    Bucket* tombstone = NULL;

    while (true) {
        Bucket* bucket = &buckets[i];
        if (bucket->state == BUCKET_OCCUPIED) {
            if (hash == bucket->hash && equals(key, bucket->key)) {
                return bucket;
            }
        } else if (bucket->state == BUCKET_EMPTY) {
            return tombstone != NULL ? tombstone : bucket;
        } else if (tombstone == NULL) {
            tombstone = bucket;
        }

        i = (i + 1) % capacity;
    }
}

static DataStructureError HashTable_rehash(HashTable* table, size_t capacity) {
    if (table == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (capacity > SIZE_MAX / sizeof(Bucket)) {
        return DS_ERROR_OVERFLOW;
    }

    if (capacity < table->capacity) {
        return DS_OKAY;
    }

    Bucket* buckets = malloc(sizeof(Bucket) * capacity);
    if (buckets == NULL) {
        return DS_ERROR_MALLOC_FAIL;
    }

    for (size_t i = 0; i < capacity; ++i) {
        DataStructureError error = Bucket_init(&buckets[i], table->key_size, table->value_size);
        if (error != DS_OKAY) {
            for (size_t j = i; j-- > 0;) {
                Bucket_free(&buckets[j]);
            }

            free(buckets);
            return error;
        }
    }

    size_t new_size = 0;
    for (size_t i = 0; i < table->capacity; ++i) {
        Bucket* bucket = &table->buckets[i];
        if (bucket->state == BUCKET_EMPTY || bucket->state == BUCKET_TOMBSTONE) {
            continue;
        }

        Bucket* destination = HashTable_find_bucket(buckets, capacity, bucket->key,
                                          bucket->hash, table->equals);

        memcpy(destination->key, bucket->key, table->key_size);
        memcpy(destination->value, bucket->value, table->value_size);
        destination->hash = bucket->hash;
        destination->state = bucket->state;
        ++new_size;
    }

    for (size_t i = 0; i < table->capacity; ++i) {
        Bucket_free(&table->buckets[i]);
    }

    free(table->buckets);
    table->buckets = buckets;
    table->capacity = capacity;
    table->size = new_size;

    return DS_OKAY;
}

static DataStructureError HashTable_get(const HashTable* table, const void* key, void* value) {
    if (table == NULL || key == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (table->capacity == 0) {
        return DS_ERROR_KEY_DNE;
    }

    uint64_t hash = table->hash(key);
    const Bucket* bucket = HashTable_find_bucket(table->buckets, table->capacity, key, hash, table->equals);

    if (bucket->state == BUCKET_EMPTY || bucket->state == BUCKET_TOMBSTONE) {
        return DS_ERROR_KEY_DNE;
    }

    memcpy(value, bucket->value, table->value_size);

    return DS_OKAY;
}

static DataStructureError HashTable_set(HashTable* table, const void* key, const void* value, bool* new_key) {
    if (table == NULL || key == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (table->capacity == 0) {
        DataStructureError error = HashTable_rehash(table, 16);
        if (error != DS_OKAY) {
            return error;
        }
    }

    uint64_t hash = table->hash(key);
    Bucket* bucket = HashTable_find_bucket(table->buckets, table->capacity, key, hash, table->equals);
    bool is_new_key = bucket->state == BUCKET_EMPTY || bucket->state == BUCKET_TOMBSTONE;

    if (is_new_key) {
        if (table->capacity - table->size <= table->capacity / 4) {
            if (table->capacity > SIZE_MAX / 2) {
                return DS_ERROR_OVERFLOW;
            }

            DataStructureError error = HashTable_rehash(table, 2 * table->capacity);
            if (error != DS_OKAY) {
                return error;
            }

            bucket = HashTable_find_bucket(table->buckets, table->capacity, key, hash, table->equals);
        }

        memcpy(bucket->key, key, table->key_size);
        memcpy(bucket->value, value, table->value_size);
        bucket->hash = hash;
        bucket->state = BUCKET_OCCUPIED;
        ++table->size;
    } else {
        memcpy(bucket->value, value, table->value_size);
    }

    if (new_key != NULL) {
        *new_key = is_new_key;
    }

    return DS_OKAY;
}

static DataStructureError HashTable_remove(HashTable* table, const void* key) {
    if (table == NULL || key == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (table->capacity == 0) {
        return DS_ERROR_KEY_DNE;
    }

    uint64_t hash = table->hash(key);
    Bucket* bucket = HashTable_find_bucket(table->buckets, table->capacity, key, hash, table->equals);

    if (bucket->state == BUCKET_EMPTY || bucket->state == BUCKET_TOMBSTONE) {
        return DS_ERROR_KEY_DNE;
    }

    bucket->state = BUCKET_TOMBSTONE;
    --table->size;

    return DS_OKAY;
}

static DataStructureError HashTable_clear(HashTable* table) {
    if (table == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    for (size_t i = 0; i < table->capacity; ++i) {
        table->buckets[i].hash = 0;
        table->buckets[i].state = BUCKET_EMPTY;
    }

    table->size = 0;

    return DS_OKAY;
}

static bool HashTable_is_empty(const HashTable* table) {
    return table == NULL || table->size == 0;
}

#endif