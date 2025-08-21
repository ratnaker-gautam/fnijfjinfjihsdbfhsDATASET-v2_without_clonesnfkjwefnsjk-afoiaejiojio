//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRLEN 1024
#define MAX_OBJS 10

typedef struct {
    char *name;
    int age;
} person;

void *malloc_with_name(size_t size, const char *name) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Error: malloc failed\n");
        return NULL;
    }
    printf("Memory allocated at address %p with name %s\n", ptr, name);
    return ptr;
}

void free_with_name(void *ptr, const char *name) {
    if (ptr == NULL) {
        printf("Error: free called with null pointer\n");
        return;
    }
    printf("Memory deallocated at address %p with name %s\n", ptr, name);
    free(ptr);
}

int main() {
    person *people = malloc_with_name(MAX_OBJS * sizeof(person), "People");
    if (people == NULL) {
        printf("Error: malloc failed\n");
        return 1;
    }

    // Create some people
    people[0].name = "Alice";
    people[0].age = 25;
    people[1].name = "Bob";
    people[1].age = 30;
    people[2].name = "Charlie";
    people[2].age = 35;

    // Print out the memory layout
    printf("Memory layout: \n");
    for (int i = 0; i < MAX_OBJS; i++) {
        printf("Person %d: %p\n", i, people[i].name);
    }

    // Free the memory
    free_with_name(people, "People");

    return 0;
}