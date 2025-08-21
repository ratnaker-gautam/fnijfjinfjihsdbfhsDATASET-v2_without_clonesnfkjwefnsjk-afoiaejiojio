//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

// Protected data types and functions
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} person_t;

void print_name(person_t *person);
void print_age(person_t *person);

// Protected functions
void set_name(person_t *person, char *name);
void set_age(person_t *person, int age);

int main() {
    person_t person;

    // Set name and age
    set_name(&person, "Alice");
    set_age(&person, 25);

    // Print name and age
    print_name(&person);
    print_age(&person);

    return 0;
}

// Print name
void print_name(person_t *person) {
    printf("Name: %s\n", person->name);
}

// Print age
void print_age(person_t *person) {
    printf("Age: %d\n", person->age);
}

// Set name
void set_name(person_t *person, char *name) {
    strcpy(person->name, name);
}

// Set age
void set_age(person_t *person, int age) {
    person->age = age;
}