#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "data_structure_error.h"

#define DATA_PTR_AT(array_ptr, pos) ((char*)(array_ptr)->data + (array_ptr)->element_size * (pos))

typedef struct {
    void* data;
    size_t capacity;
    size_t size;
    size_t element_size;
} DynamicArray;

static DataStructureError DynamicArray_init(DynamicArray* array, size_t element_size) {
    if (array == NULL || element_size == 0) {
        return DS_ERROR_INVALID_ARG;
    }

    array->data = NULL;
    array->capacity = 0;
    array->size = 0;
    array->element_size = element_size;

    return DS_OKAY;
}

static DataStructureError DynamicArray_free(DynamicArray* array) {
    if (array == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    free(array->data);
    array->data = NULL;
    array->capacity = 0;
    array->size = 0;

    return DS_OKAY;
}

static DataStructureError DynamicArray_reserve(DynamicArray* array, size_t capacity) {
    if (array == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (capacity > array->capacity) {
        if (capacity > SIZE_MAX / array->element_size) {
            return DS_ERROR_OVERFLOW;
        }

        void* new_data = realloc(array->data, array->element_size * capacity);
        if (new_data == NULL) {
            return DS_ERROR_MALLOC_FAIL;
        }

        array->data = new_data;
        array->capacity = capacity;
    }

    return DS_OKAY;
}

static DataStructureError DynamicArray_resize(DynamicArray* array, size_t size) {
    if (array == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    DataStructureError error = DynamicArray_reserve(array, size);
    if (error != DS_OKAY) {
        return error;
    }

    if (size > array->size) {
        memset(DATA_PTR_AT(array, array->size), 0, array->element_size * (size - array->size));
    }

    array->size = size;

    return DS_OKAY;
}

static DataStructureError DynamicArray_get(const DynamicArray* array, size_t index, void* value) {
    if (array == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (index >= array->size) {
        return DS_ERROR_OOB;
    }

    memcpy(value, DATA_PTR_AT(array, index), array->element_size);
    return DS_OKAY;
}

static DataStructureError DynamicArray_set(DynamicArray* array, size_t index, const void* value) {
    if (array == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (index >= array->size) {
        return DS_ERROR_OOB;
    }

    memcpy(DATA_PTR_AT(array, index), value, array->element_size);
    return DS_OKAY;
}

static DataStructureError DynamicArray_push_back(DynamicArray* array, const void* value) {
    if (array == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (array->capacity == array->size) {
        if (array->capacity > SIZE_MAX / 2) {
            return DS_ERROR_OVERFLOW;
        }

        size_t new_capacity = array->capacity > 0 ? 2 * array->capacity : 16;
        DataStructureError error = DynamicArray_reserve(array, new_capacity);
        if (error != DS_OKAY) {
            return error;
        }
    }

    memcpy(DATA_PTR_AT(array, array->size), value, array->element_size);
    ++array->size;

    return DS_OKAY;
}

static DataStructureError DynamicArray_pop_back(DynamicArray* array, void* value) {
    if (array == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (array->size == 0) {
        return DS_ERROR_OOB;
    }

    if (value != NULL) {
        memcpy(value, DATA_PTR_AT(array, array->size - 1), array->element_size);
    }

    --array->size;

    return DS_OKAY;
}

static DataStructureError DynamicArray_insert(DynamicArray* array, size_t index, const void* values, size_t count) {
    if (array == NULL || values == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (index > array->size) {
        return DS_ERROR_OOB;
    }

    if (count > SIZE_MAX - array->size) {
        return DS_ERROR_OVERFLOW;
    }

    if (count ==  0) {
        return DS_OKAY;
    }

    if (count > array->capacity - array->size) {
        size_t new_capacity = array->capacity > 0 ? array->capacity : 16;

        while (count > new_capacity - array->size) {
            if (new_capacity > SIZE_MAX / 2) {
                return DS_ERROR_OVERFLOW;
            }

            new_capacity *= 2;
        }

        DataStructureError error = DynamicArray_reserve(array, new_capacity);
        if (error != DS_OKAY) {
            return error;
        }
    }

    memmove(DATA_PTR_AT(array, index + count), DATA_PTR_AT(array, index), array->element_size * (array->size - index));
    memcpy(DATA_PTR_AT(array, index), values, array->element_size * count);
    array->size += count;

    return DS_OKAY;
}

static DataStructureError DynamicArray_remove(DynamicArray* array, size_t index, size_t count) {
    if (array == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (index > array->size || count > array->size - index) {
        return DS_ERROR_OOB;
    }

    if (count ==  0) {
        return DS_OKAY;
    }

    memmove(DATA_PTR_AT(array, index), DATA_PTR_AT(array, index + count), array->element_size * (array->size - index - count));
    array->size -= count;

    return DS_OKAY;
}

static DataStructureError DynamicArray_clear(DynamicArray* array) {
    if (array == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    array->size = 0;

    return DS_OKAY;
}

static bool DynamicArray_is_empty(const DynamicArray* array) {
    return array == NULL || array->size == 0;
}

#undef DATA_PTR_AT

#endif