//Falcon-180B DATASET v1.0 Category: Memory management ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// define a struct to represent a person
typedef struct {
    char* name;
    int age;
} Person;

// function to initialize a person struct
void init_person(Person* p, char* name, int age) {
    p->name = name;
    p->age = age;
}

// function to print a person struct
void print_person(Person* p) {
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
}

// function to allocate memory for a person struct
Person* allocate_person(void) {
    Person* p = (Person*) malloc(sizeof(Person));
    if (p == NULL) {
        printf("Error: could not allocate memory for person\n");
        exit(1);
    }
    return p;
}

// function to free memory for a person struct
void free_person(Person* p) {
    free(p->name);
    free(p);
}

// main function
int main(void) {
    // allocate memory for a person struct
    Person* p = allocate_person();

    // initialize the person struct
    init_person(p, "John", 30);

    // print the person struct
    print_person(p);

    // free memory for the person struct
    free_person(p);

    return 0;
}