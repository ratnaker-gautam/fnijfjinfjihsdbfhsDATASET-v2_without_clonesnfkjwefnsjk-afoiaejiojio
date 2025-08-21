//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 20
#define MAX_OBJS 10

typedef struct {
    char *name;
    int age;
} person;

void *malloc_with_name(size_t size, const char *name) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Error: Unable to allocate memory\n");
        return NULL;
    }
    printf("Allocated memory at address: %p with name: %s\n", ptr, name);
    return ptr;
}

void free_with_name(void *ptr, const char *name) {
    if (ptr == NULL) {
        printf("Error: Trying to free null pointer\n");
        return;
    }
    printf("Freeing memory at address: %p with name: %s\n", ptr, name);
    free(ptr);
}

int main() {
    person *persons = NULL;

    // Allocate memory for persons array
    persons = (person *)malloc_with_name(MAX_OBJS * sizeof(person), "Persons array");
    if (persons == NULL) {
        printf("Error: Unable to allocate memory for persons array\n");
        return 1;
    }

    // Create some persons and store them in the array
    for (int i = 0; i < MAX_OBJS; i++) {
        persons[i].name = malloc_with_name(20, "Person #");
        persons[i].age = i % 2 == 0 ? 25 : 30;
        if (persons[i].name == NULL) {
            printf("Error: Unable to allocate memory for person #%d name\n", i);
            break;
        }
    }

    // Print the persons information
    for (int i = 0; i < MAX_OBJS; i++) {
        printf("%d: %s (%d years old)\n", i, persons[i].name, persons[i].age);
    }

    // Free the memory allocated for the persons array
    free_with_name(persons, "Persons array");

    return 0;
}