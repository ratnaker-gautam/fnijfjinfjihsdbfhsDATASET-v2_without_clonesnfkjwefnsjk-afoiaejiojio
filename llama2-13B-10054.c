//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 50
#define MAX_OBJS 10

typedef struct {
    char *name;
    int age;
} person_t;

void *malloc_with_name(size_t size, const char *name) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Memory allocation failed for %s\n", name);
        return NULL;
    }
    printf("Allocated %zu bytes for %s\n", size, name);
    return ptr;
}

void free_with_name(void *ptr, const char *name) {
    if (ptr == NULL) {
        printf("Invalid pointer for %s\n", name);
        return;
    }
    printf("Freed %zu bytes for %s\n", ptr, name);
    free(ptr);
}

int main() {
    person_t *people = malloc(MAX_OBJS * sizeof(person_t));
    if (people == NULL) {
        printf("Memory allocation failed for people\n");
        return 1;
    }

    // Allocate memory for each person
    for (int i = 0; i < MAX_OBJS; i++) {
        people[i].name = malloc_with_name(strlen("Person ") + 1, "Person ");
        if (people[i].name == NULL) {
            printf("Memory allocation failed for person %d\n", i);
            break;
        }
        people[i].age = rand() % 100;
    }

    // Print the allocated memory
    for (int i = 0; i < MAX_OBJS; i++) {
        printf("%d: %s (%d)\n", i, people[i].name, people[i].age);
    }

    // Free the memory
    for (int i = 0; i < MAX_OBJS; i++) {
        free_with_name(people[i].name, "Person ");
    }
    free(people);

    return 0;
}