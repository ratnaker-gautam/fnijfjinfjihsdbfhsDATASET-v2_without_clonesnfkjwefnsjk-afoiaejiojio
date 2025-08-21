//Falcon-180B DATASET v1.0 Category: Memory management ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *name;
    int age;
    char *gender;
} Person;

void init_person(Person *person) {
    person->name = NULL;
    person->age = 0;
    person->gender = NULL;
}

void set_name(Person *person, char *name) {
    if (person->name!= NULL) {
        free(person->name);
    }
    person->name = strdup(name);
}

void set_age(Person *person, int age) {
    person->age = age;
}

void set_gender(Person *person, char *gender) {
    if (person->gender!= NULL) {
        free(person->gender);
    }
    person->gender = strdup(gender);
}

void print_person(Person *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Gender: %s\n", person->gender);
}

void free_person(Person *person) {
    if (person->name!= NULL) {
        free(person->name);
        person->name = NULL;
    }
    if (person->gender!= NULL) {
        free(person->gender);
        person->gender = NULL;
    }
}

int main() {
    Person person;
    init_person(&person);

    set_name(&person, "John Doe");
    set_age(&person, 25);
    set_gender(&person, "Male");

    print_person(&person);

    free_person(&person);

    return 0;
}