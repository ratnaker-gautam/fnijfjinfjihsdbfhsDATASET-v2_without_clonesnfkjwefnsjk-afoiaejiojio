//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MEMORY_SIZE 1000

typedef struct {
    char name[20];
    int age;
} person;

void *allocate_memory(size_t size) {
    void *memory = malloc(size);
    if (memory == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    return memory;
}

void deallocate_memory(void *memory, size_t size) {
    free(memory);
}

int main() {
    // Create an array of 1000 integers
    int *array = allocate_memory(MEMORY_SIZE * sizeof(int));
    for (int i = 0; i < MEMORY_SIZE; i++) {
        array[i] = i * 2;
    }

    // Create 1000 structures
    person *people = allocate_memory(MEMORY_SIZE * sizeof(person));
    for (int i = 0; i < MEMORY_SIZE; i++) {
        sprintf(people[i].name, "Person %d", i);
        people[i].age = i;
    }

    // Invade the memory!
    for (int i = 0; i < MEMORY_SIZE; i++) {
        array[i] = people[i].age;
    }

    // Deallocate the memory
    deallocate_memory(array, MEMORY_SIZE * sizeof(int));
    deallocate_memory(people, MEMORY_SIZE * sizeof(person));

    return 0;
}