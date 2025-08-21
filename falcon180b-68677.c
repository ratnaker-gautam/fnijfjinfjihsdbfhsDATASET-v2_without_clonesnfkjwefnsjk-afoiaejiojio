//Falcon-180B DATASET v1.0 Category: Memory management ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *name;
    int age;
} Person;

void *my_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Error: Out of memory!\n");
        exit(1);
    }
    return ptr;
}

void my_free(void *ptr) {
    free(ptr);
}

int main() {
    char *str = my_malloc(MAX_SIZE);
    strcpy(str, "Hello, world!");
    printf("String: %s\n", str);
    my_free(str);

    // Allocate memory for an array of Person structs
    Person *people = my_malloc(MAX_SIZE * sizeof(Person));

    // Initialize the array with some data
    for (int i = 0; i < MAX_SIZE; i++) {
        people[i].name = my_malloc(MAX_SIZE);
        strcpy(people[i].name, "Person ");
        char *age_str = my_malloc(MAX_SIZE);
        sprintf(age_str, "%d", i + 1);
        people[i].age = atoi(age_str);
        my_free(age_str);
    }

    // Print out the data
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("Name: %s\nAge: %d\n", people[i].name, people[i].age);
    }

    // Free the memory used by the array and its elements
    for (int i = 0; i < MAX_SIZE; i++) {
        my_free(people[i].name);
    }
    my_free(people);

    return 0;
}