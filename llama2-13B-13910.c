//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRLEN 100
#define MAX_ARRAY_SIZE 10

typedef struct {
    char *name;
    int age;
} person_t;

void *mem_alloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void mem_free(void *ptr) {
    free(ptr);
}

int main() {
    person_t *people = NULL;
    int i;

    // Allocate memory for an array of people
    people = (person_t *)mem_alloc(MAX_ARRAY_SIZE * sizeof(person_t));
    if (people == NULL) {
        return 1;
    }

    // Initialize the array of people
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        people[i].name = malloc(MAX_STRLEN);
        people[i].age = rand() % 100;
        snprintf(people[i].name, MAX_STRLEN, "Person %d", i);
    }

    // Use the memory allocated for the array of people
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("Person %d: %s (%d years old)\n", i, people[i].name, people[i].age);
    }

    // Free the memory allocated for the array of people
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        mem_free(people[i].name);
    }
    mem_free(people);

    return 0;
}