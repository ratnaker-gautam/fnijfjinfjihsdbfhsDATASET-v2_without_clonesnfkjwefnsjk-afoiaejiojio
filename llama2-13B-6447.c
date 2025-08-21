//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

// Structure to hold person's name and age
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} person_t;

// Function to create a new person
person_t* create_person(const char* name, int age) {
    // Check if the name is too long
    if (strlen(name) > MAX_NAME_LEN) {
        printf("Error: Name too long\n");
        return NULL;
    }

    // Check if the age is negative
    if (age < 0) {
        printf("Error: Age must be positive\n");
        return NULL;
    }

    // Allocate memory for the person struct
    person_t* p = malloc(sizeof(person_t));
    if (!p) {
        printf("Error: Memory allocation failed\n");
        return NULL;
    }

    // Copy the name and age into the struct
    strcpy(p->name, name);
    p->age = age;

    return p;
}

// Function to print a person's information
void print_person(person_t* p) {
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
}

int main() {
    // Create a new person
    person_t* p = create_person("Alice", 25);
    if (!p) {
        printf("Error creating person\n");
        return 1;
    }

    // Print the person's information
    print_person(p);

    // Free the memory allocated for the person struct
    free(p);

    return 0;
}