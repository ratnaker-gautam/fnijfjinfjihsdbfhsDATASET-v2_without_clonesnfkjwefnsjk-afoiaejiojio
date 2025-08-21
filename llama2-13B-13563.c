//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <memory.h>

#define MAX_STR_LEN 1024
#define MAX_OBJS 10

typedef struct {
    char *name;
    int age;
} person;

void *mem_alloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void mem_free(void *ptr) {
    free(ptr);
}

int main() {
    person *people = NULL;
    int i;

    // Allocate memory for an array of people
    people = (person *)mem_alloc(MAX_OBJS * sizeof(person));
    if (people == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    // Initialize the array of people
    for (i = 0; i < MAX_OBJS; i++) {
        people[i].name = "Person";
        people[i].age = 25;
    }

    // Print the array of people
    for (i = 0; i < MAX_OBJS; i++) {
        printf("%d: %s %d\n", i, people[i].name, people[i].age);
    }

    // Free the memory allocated for the array of people
    mem_free(people);

    return 0;
}