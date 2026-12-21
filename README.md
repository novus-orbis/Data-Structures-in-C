# Data Structures in C
This is a header only library that demonstrates generic data structures in C by using void points.
It implements several common data structures with functions to operate on them, and the library also includes custom error codes for error handling.

# Implemented Data Structures
- Dynamic Array
    - Growable contiguous array
- Doubly Linked List
    - Typical linked list implementation
- Double-Ended Queue
    - Contiguous storage since it uses a circular buffer
    - Grows as needed
- Hash Table
    - Uses open addressing with linear probing
    - Requires upon initialization function pointers for hashing keys and comparing their equality

# Error Codes and Error Handling
The library features an enum called `DataStructureError`. The enum has constants that represent error codes with different meanings. Most library functions return error codes, and those return values can be tested against `DS_OKAY` to determine of a function succeeded.
| Enum Constant / Error Code | Meaning |
| :--- | :--- |
| `DS_OKAY` | Indicates that no error occurred. |
| `DS_ERROR_INVALID_ARG` | Indicates that an argument passed to a function was invalid (e.g. null pointers or zero element size). |
| `DS_ERROR_OOB` | OOB stands for "out of bounds". Returned when an operation that takes an index receives one that is too large or when attempting to pop a value from an empty container |
| `DS_ERROR_KEY_DNE` | DNE stands for "does not exist". Returned when attempting to get or remove from a hash table with a key that is not present. |
| `DS_ERROR_MALLOC_FAIL` | Should rarely occur. Returned when a function that allocates memory fails to do so, such as a reserve function. |
| `DS_ERROR_OVERFLOW` | Should rarely occur. Returned when the size or size in bytes of a requested allocation exceeds SIZE_MAX (i.e. the max value of size_t). |

# Example Code
### Hash Table Usage
```c
#include <hash_table.h>
#include <stdio.h>
#include <string.h>

uint64_t fnv1a_hash(const void* str) {
    uint64_t hash = 0xcbf29ce484222325ull;

    const char* bytes = str;
    while (*bytes != '\0') {
        hash ^= *bytes;
        hash *= 0x100000001b3ull;
        ++bytes;
    }

    return hash;
}

bool str_equals(const void* a, const void* b) {
    return strcmp(a, b) == 0;
}

int main() {
    HashTable table;
    HashTable_init(&table, sizeof(const char*), sizeof(const char*), fnv1a_hash, str_equals);

    const char* keys[] = {
        "Case",
        "Forrest",
        "Mateo",
        "Joseph",
        "Darren"
    };

    const char* values[] = {
        "D. Baker",
        "Waldron",
        "O. Algo",
        "J. Bartolozzi",
        "Watkins Jr."
    };

    for (int i = 0; i < sizeof(keys) / sizeof(*keys); ++i) {
        if (HashTable_set(&table, &keys[i], &values[i], NULL) != DS_OKAY) {
            return 1;
        }
    }

    HashTable_remove(&table, &keys[2]);

    {
        const char* key = "kies";
        char* value;
        if (HashTable_get(&table, &key, &value) == DS_ERROR_KEY_DNE) {
            printf("'%s' is not a hash table key\n", key);
        }
    }

    for (int i = 0; i < sizeof(keys) / sizeof(*keys); ++i) {
        char* value;
        if (HashTable_get(&table, &keys[i], &value) == DS_OKAY) {
            printf("%s %s\n", keys[i], value);
        }
    }

    HashTable_free(&table);

    return 0;
}
```
### Expected Output
```
'kies' is not a hash table key
Case D. Baker
Forrest Waldron
Joseph J. Bartolozzi
Darren Watkins Jr.
```
### Deque Rotation
```c
#include <deque.h>
#include <stdio.h>

int main() {
    Deque deque;
    Deque_init(&deque, sizeof(int));

    for (int i = 0; i < 16; ++i) {
        if (Deque_push_back(&deque, &i) != DS_OKAY) {
            return 1;
        }
    }

    for (int i = 0; i < deque.size / 2; ++i) {
        int value;
        Deque_pop_back(&deque, &value);
        Deque_push_front(&deque, &value);
    }

    while (!Deque_is_empty(&deque)) {
        int value;
        Deque_pop_front(&deque, &value);
        printf("%d ", value);
    }

    Deque_free(&deque);

    return 0;
}
```
### Expected Output
```
8 9 10 11 12 13 14 15 0 1 2 3 4 5 6 7
```
