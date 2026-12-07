#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "data_structure_error.h"

typedef struct Node {
    struct Node* previous;
    struct Node* next;
    char value[];
} Node;

static Node* ListNode_new(const void* value, size_t value_size) {
    assert(value_size != 0);

    Node* new_node = malloc(sizeof(Node) + value_size);
    if (new_node == NULL) {
        return NULL;
    }

    new_node->previous = NULL;
    new_node->next = NULL;

    if (value != NULL) {
        memcpy(new_node->value, value, value_size);
    } else {
        memset(new_node->value, 0, value_size);
    }

    return new_node;
}

typedef struct {
    Node* head;
    Node* tail;
    size_t size;
    size_t element_size;
} LinkedList;

static DataStructureError LinkedList_init(LinkedList* list, size_t element_size) {
    if (list == NULL || element_size == 0) {
        return DS_ERROR_INVALID_ARG;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    list->element_size = element_size;

    return DS_OKAY;
}

static DataStructureError LinkedList_free(LinkedList* list) {
    if (list == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    Node* node = list->head;
    while (node != NULL) {
        Node* next = node->next;
        free(node);
        node = next;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return DS_OKAY;
}

static DataStructureError LinkedList_append_node(LinkedList* list, Node* node) {
    if (list == NULL || node == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (list->size == 0) {
        list->tail = list->head = node;
    } else {
        node->previous = list->tail;
        list->tail->next = node;
        list->tail = node;
    }

    ++list->size;

    return DS_OKAY;
}

static DataStructureError LinkedList_pop_back(LinkedList* list, void* value);

static DataStructureError LinkedList_resize(LinkedList* list, size_t size) {
    if (size > list->size) {
        for (size_t i = list->size; i < size; ++i) {
            Node* new_node = ListNode_new(NULL, list->element_size);
            if (new_node == NULL) {
                return DS_ERROR_MALLOC_FAIL;
            }

            LinkedList_append_node(list, new_node);
        }
    } else {
        while (list->size > size) {
            LinkedList_pop_back(list, NULL);
        }
    }

    return DS_OKAY;
}

static DataStructureError LinkedList_get(const LinkedList* list, size_t index, void* value) {
    if (list == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (index >= list->size) {
        return DS_ERROR_OOB;
    }

    const Node* node;
    if (index <= list->size / 2) {
        node = list->head;
        for (size_t i = 0; i < index; ++i) {
            node = node->next;
        }
    } else {
        node = list->tail;
        for (size_t i = 0; i < list->size - index - 1; ++i) {
            node = node->previous;
        }
    }

    memcpy(value, node->value, list->element_size);

    return DS_OKAY;
}

static DataStructureError LinkedList_set(LinkedList* list, size_t index, const void* value) {
    if (list == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (index >= list->size) {
        return DS_ERROR_OOB;
    }

    Node* node;
    if (index <= list->size / 2) {
        node = list->head;
        for (size_t i = 0; i < index; ++i) {
            node = node->next;
        }
    } else {
        node = list->tail;
        for (size_t i = 0; i < list->size - index - 1; ++i) {
            node = node->previous;
        }
    }

    memcpy(node->value, value, list->element_size);

    return DS_OKAY;
}

static DataStructureError LinkedList_push_front(LinkedList* list, const void* value) {
    if (list == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    Node* new_node = ListNode_new(value, list->element_size);
    if (new_node == NULL) {
        return DS_ERROR_MALLOC_FAIL;
    }

    if (list->size == 0) {
        list->tail = list->head = new_node;
    } else {
        new_node->next = list->head;
        list->head->previous = new_node;
        list->head = new_node;
    }

    ++list->size;

    return DS_OKAY;
}

static DataStructureError LinkedList_push_back(LinkedList* list, const void* value) {
    if (list == NULL || value == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    Node* new_node = ListNode_new(value, list->element_size);
    if (new_node == NULL) {
        return DS_ERROR_MALLOC_FAIL;
    }

    LinkedList_append_node(list, new_node);

    return DS_OKAY;
}

static DataStructureError LinkedList_pop_front(LinkedList* list, void* value) {
    if (list == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (list->size == 0) {
        return DS_ERROR_OOB;
    }

    Node* front = list->head;

    if (value != NULL) {
        memcpy(value, front->value, list->element_size);
    }
    
    list->head = front->next;
    if (list->head != NULL) {
        list->head->previous = NULL;
    } else {
        list->tail = NULL;
    }
    
    --list->size;

    free(front);

    return DS_OKAY;
}

static DataStructureError LinkedList_pop_back(LinkedList* list, void* value) {
    if (list == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (list->size == 0) {
        return DS_ERROR_OOB;
    }

    Node* back = list->tail;

    if (value != NULL) {
        memcpy(value, back->value, list->element_size);
    }

    list->tail = back->previous;
    if (list->tail != NULL) {
        list->tail->next = NULL;
    } else {
        list->head = NULL;
    }
    
    --list->size;

    free(back);

    return DS_OKAY;
}

static DataStructureError LinkedList_insert(LinkedList* list, size_t index, const void* values, size_t count) {
    if (list == NULL || values == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (index > list->size) {
        return DS_ERROR_OOB;
    }

    if (count > SIZE_MAX - list->size) {
        return DS_ERROR_OVERFLOW;
    }

    if (count == 0) {
        return DS_OKAY;
    }

    const char* elements = values;

    Node* first = ListNode_new(elements, list->element_size);
    if (first == NULL) {
        return DS_ERROR_MALLOC_FAIL;
    }

    elements += list->element_size;

    Node* last = first;

    for (size_t i = 1; i < count; ++i) {
        Node* new_node = ListNode_new(elements, list->element_size);
        if (new_node == NULL) {
            for (size_t j = i; j-- > 0;) {
                Node* previous = last->previous;
                free(last);
                last = previous;
            }

            return DS_ERROR_MALLOC_FAIL;
        }

        new_node->previous = last;
        last->next = new_node;
        last = new_node;

        elements += list->element_size;
    }

    if (list->head == NULL) {
        list->head = first;
        list->tail = last;
    } else if (index == 0) {
        last->next = list->head;
        list->head->previous = last;
        list->head = first;
    } else {
        Node* insert_point = list->head;
        for (size_t i = 0; i < index - 1; ++i) {
            insert_point = insert_point->next;
        }

        first->previous = insert_point;
        last->next = insert_point->next;

        if (index < list->size) {
            insert_point->next->previous = last;
        } else {
            list->tail = last;
        }
        
        insert_point->next = first;
    }

    list->size += count;

    return DS_OKAY;
}

static DataStructureError LinkedList_remove(LinkedList* list, size_t index, size_t count) {
    if (list == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    if (index > list->size || count > list->size - index) {
        return DS_ERROR_OOB;
    }

    if (count ==  0) {
        return DS_OKAY;
    }

    Node* remove_point = list->head;
    for (size_t i = 0; i < index; ++i) {
        remove_point = remove_point->next;
    }

    Node* before = remove_point->previous;

    for (size_t i = 0; i < count; ++i) {
        Node* next = remove_point->next;
        free(remove_point);
        remove_point = next;
    }

    Node* after = remove_point;

    if (before != NULL) {
        before->next = after;
    } else {
        list->head = after;
    }

    if (after != NULL) {
        after->previous = before;
    } else {
        list->tail = before;
    }

    list->size -= count;

    return DS_OKAY;
}

static DataStructureError LinkedList_clear(LinkedList* list) {
    if (list == NULL) {
        return DS_ERROR_INVALID_ARG;
    }

    Node* node = list->head;
    while (node != NULL) {
        Node* next = node->next;
        free(node);
        node = next;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;

    return DS_OKAY;
}

static bool LinkedList_is_empty(const LinkedList* list) {
    return list == NULL || list->size == 0;
}

#endif