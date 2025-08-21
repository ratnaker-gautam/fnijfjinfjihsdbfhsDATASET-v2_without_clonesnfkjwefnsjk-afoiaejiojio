//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_MEMORY 1024
#define MAX_OBJECTS 100

typedef struct {
    char *name;
    int age;
} person;

void *malloc_grateful(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Oh no! Couldn't allocate memory! Size: %zu\n", size);
        return NULL;
    }
    printf("Yay! Allocated %zu bytes at address %p\n", size, ptr);
    return ptr;
}

void free_grateful(void *ptr) {
    if (ptr == NULL) {
        printf("Oops! Trying to free NULL pointer!\n");
        return;
    }
    printf("Aww, saying goodbye to %p\n", ptr);
    free(ptr);
}

int main() {
    person *people = malloc_grateful(sizeof(person) * MAX_OBJECTS);
    if (people == NULL) {
        printf("Out of memory! Can't create array of %d person objects\n", MAX_OBJECTS);
        return 1;
    }

    for (int i = 0; i < MAX_OBJECTS; i++) {
        people[i].name = malloc_grateful(20); // allocate memory for name
        people[i].age = i % 10; // generate age
        printf("Person %d: Name is %s, age is %d\n", i, people[i].name, people[i].age);
    }

    // test freeing a single object
    free_grateful(people[5].name);
    printf("After freeing name, people[5].name is %p\n", people[5].name);

    // test freeing the entire array
    free_grateful(people);
    printf("After freeing entire array, people is %p\n", people);

    return 0;
}