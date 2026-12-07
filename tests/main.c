#include <stdio.h>

#include "hash_table.h"

uint64_t int_hash(const void* value) {
    return *(const int*)value;
}

bool int_equals(const void* a, const void* b) {
    return *(const int*)a == *(const int*)b;
}

int main() {
    HashTable table;
    HashTable_init(&table, sizeof(int), sizeof(double), int_hash, int_equals);

    double phi = 1.61803;
    double e = 2.71828;
    double pi = 3.14159;

    int key1 = 5532;
    HashTable_set(&table, &key1, &phi, NULL);

    int key2 = 62465;
    HashTable_set(&table, &key2, &e, NULL);

    int key3 = 12576;
    HashTable_set(&table, &key3, &pi, NULL);

    double value = 1.23456;
    HashTable_set(&table, &key2, &value, NULL);

    double get_result = 0.0;
    HashTable_get(&table, &key2, &get_result);

    printf("%g\n", get_result);

    HashTable_free(&table);

    return 0;
}