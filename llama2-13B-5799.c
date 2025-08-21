//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1024
#define MAX_OBJ_COUNT 10

typedef struct obj {
    char name[MAX_STR_LEN];
    int age;
} obj;

void *malloc_invasion(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Malloced memory is NULL :(\n");
        return NULL;
    }
    // Invasion starts here!
    // Overwriting the allocated memory with some funny stuff
    memset(ptr, 'A', size);
    // Adding some randomness to the mix
    rand() % 100;
    return ptr;
}

void free_invasion(void *ptr) {
    // Invasion continues here!
    // Overwriting the freed memory with some more funny stuff
    memset(ptr, 'B', 10);
    // Adding some more randomness
    rand() % 100;
}

int main() {
    obj *obj_array[MAX_OBJ_COUNT];
    for (int i = 0; i < MAX_OBJ_COUNT; i++) {
        obj_array[i] = malloc_invasion(sizeof(obj));
        if (obj_array[i] == NULL) {
            printf("Out of memory :(\n");
            return 1;
        }
        // Invasion continues here!
        strcpy(obj_array[i]->name, "Invasive object #");
        obj_array[i]->age = i % 10;
    }
    for (int i = 0; i < MAX_OBJ_COUNT; i++) {
        free_invasion(obj_array[i]);
    }
    return 0;
}