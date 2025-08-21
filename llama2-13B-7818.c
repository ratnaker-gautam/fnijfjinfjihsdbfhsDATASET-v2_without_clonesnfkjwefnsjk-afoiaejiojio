//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OBJS 1024
#define MAX_SIZE 1024

typedef struct obj {
    int id;
    char *name;
    void *data;
} obj_t;

typedef struct heap {
    obj_t *array;
    int capacity;
    int size;
} heap_t;

void init_heap(heap_t *h) {
    h->array = calloc(MAX_OBJS, sizeof(obj_t));
    h->capacity = MAX_OBJS;
    h->size = 0;
}

void insert_obj(heap_t *h, int id, char *name, void *data) {
    obj_t *obj = calloc(1, sizeof(obj_t));
    obj->id = id;
    obj->name = name;
    obj->data = data;
    if (h->size == h->capacity) {
        // Double the capacity of the heap if it's full
        h->capacity *= 2;
        h->array = realloc(h->array, h->capacity * sizeof(obj_t));
    }
    h->array[h->size++] = *obj;
}

void* get_obj(heap_t *h, int id) {
    for (int i = 0; i < h->size; i++) {
        if (h->array[i].id == id) {
            return h->array[i].data;
        }
    }
    return NULL;
}

void del_obj(heap_t *h, int id) {
    for (int i = 0; i < h->size; i++) {
        if (h->array[i].id == id) {
            // Free the memory of the object
            free(h->array[i].data);
            // Remove the object from the heap
            memmove(h->array + i, h->array + i + 1, (h->size - i - 1) * sizeof(obj_t));
            h->size--;
            return;
        }
    }
}

int main() {
    heap_t *h = calloc(1, sizeof(heap_t));
    init_heap(h);

    // Insert some objects into the heap
    insert_obj(h, 1, "Object 1", malloc(100));
    insert_obj(h, 2, "Object 2", malloc(200));
    insert_obj(h, 3, "Object 3", malloc(300));

    // Get an object from the heap
    void *data = get_obj(h, 2);
    if (data != NULL) {
        printf("Object 2 has data: %p\n", data);
    }

    // Delete an object from the heap
    del_obj(h, 2);

    // Get the remaining objects from the heap
    for (int i = 0; i < h->size; i++) {
        void *data = get_obj(h, h->array[i].id);
        if (data != NULL) {
            printf("Object %d has data: %p\n", h->array[i].id, data);
        }
    }

    return 0;
}