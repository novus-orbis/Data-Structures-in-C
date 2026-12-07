#ifndef DEQUE_H
#define DEQUE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "data_structure_error.h"

#define DATA_PTR_AT(deque_ptr, pos) ((char*)(deque_ptr)->data + (deque_ptr)->element_size * (pos))

typedef struct {
    void* data;
    size_t capacity;
    size_t size;
    size_t head;
    size_t tail;
    size_t element_size;
} Deque;

static DataStructureError Deque_init(Deque* deque, size_t element_size) {
    if (deque == NULL || element_size == 0) {
        return DS_ERROR_INVALID_ARG;
    }

    deque->data = NULL;
    deque->capacity = 0;
    deque->size = 0;
    deque->head = 0;
    deque->tail = 0;
    deque->element_size = element_size;

    return DS_OKAY;
}

static DataStructureError Deque_free(Deque* deque) {
    if (deque == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    free(deque->data);
    deque->data = NULL;
    deque->capacity = 0;
    deque->size = 0;
    deque->head = 0;
    deque->tail = 0;

    return DS_OKAY;
}

static DataStructureError Deque_reserve(Deque* deque, size_t capacity) {
    if (deque == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (capacity > deque->capacity) {
        if (capacity > SIZE_MAX / deque->element_size) {
            return DS_ERROR_OVERFLOW;
        }

        char* new_data = malloc(deque->element_size * capacity);
        if (new_data == NULL) {
            return DS_ERROR_MALLOC_FAIL;
        }

        if (deque->data != NULL) {
            for (size_t i = 0; i < deque->size; ++i) {
                memcpy(new_data + deque->element_size * i,
                       DATA_PTR_AT(deque, (deque->head + i) % deque->capacity),
                       deque->element_size);
            }

            free(deque->data);
            deque->head = 0;
            deque->tail = deque->size;
        }

        deque->data = new_data;
        deque->capacity = capacity;
    }

    return DS_OKAY;
}

static DataStructureError Deque_push_front(Deque* deque, const void* value) {
    if (deque == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (deque->capacity == deque->size) {
        if (deque->capacity > SIZE_MAX / 2) {
            return DS_ERROR_OVERFLOW;
        }

        size_t new_capacity = deque->capacity > 0 ? 2 * deque->capacity : 16;
        DataStructureError error = Deque_reserve(deque, new_capacity);
        if (error != DS_OKAY) {
            return error;
        }
    }

    deque->head = (deque->head - 1 + deque->capacity) % deque->capacity;
    memcpy(DATA_PTR_AT(deque, deque->head), value, deque->element_size);
    
    ++deque->size;

    return DS_OKAY;
}

static DataStructureError Deque_peek_front(const Deque* deque, void* value) {
    if (deque == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (deque->size == 0) {
        return DS_ERROR_OOB;
    }

    memcpy(value, DATA_PTR_AT(deque, deque->head), deque->element_size);

    return DS_OKAY;
}

static DataStructureError Deque_pop_front(Deque* deque, void* value) {
    if (deque == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (deque->size == 0) {
        return DS_ERROR_OOB;
    }

    if (value != NULL) {
        memcpy(value, DATA_PTR_AT(deque, deque->head), deque->element_size);
    }

    deque->head = (deque->head + 1) % deque->capacity;
    --deque->size;

    return DS_OKAY;
}

static DataStructureError Deque_push_back(Deque* deque, const void* value) {
    if (deque == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (deque->capacity == deque->size) {
        if (deque->capacity > SIZE_MAX / 2) {
            return DS_ERROR_OVERFLOW;
        }

        size_t new_capacity = deque->capacity > 0 ? 2 * deque->capacity : 16;
        DataStructureError error = Deque_reserve(deque, new_capacity);
        if (error != DS_OKAY) {
            return error;
        }
    }

    memcpy(DATA_PTR_AT(deque, deque->tail), value, deque->element_size);

    deque->tail = (deque->tail + 1) % deque->capacity;
    ++deque->size;

    return DS_OKAY;
}

static DataStructureError Deque_peek_back(const Deque* deque, void* value) {
    if (deque == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (deque->size == 0) {
        return DS_ERROR_OOB;
    }

    memcpy(value, DATA_PTR_AT(deque, (deque->tail - 1) % deque->capacity), deque->element_size);

    return DS_OKAY;
}

static DataStructureError Deque_pop_back(Deque* deque, void* value) {
    if (deque == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (deque->size == 0) {
        return DS_ERROR_OOB;
    }

    deque->tail = (deque->tail - 1) % deque->capacity;

    if (value != NULL) {
        memcpy(value, DATA_PTR_AT(deque, deque->tail), deque->element_size);
    }

    --deque->size;

    return DS_OKAY;
}

static DataStructureError Deque_clear(Deque* deque) {
    if (deque == NULL) {
        return DS_ERROR_INVALID_ARG;
    }
    
    deque->size = 0;
    deque->head = 0;
    deque->tail = 0;

    return DS_OKAY;
}

static bool Deque_is_empty(const Deque* deque) {
    return deque->data == NULL || deque->size == 0;
}

#undef DATA_PTR_AT

#endif