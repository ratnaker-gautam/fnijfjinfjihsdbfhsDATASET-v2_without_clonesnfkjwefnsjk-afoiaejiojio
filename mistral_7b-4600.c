//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_AGE 100
#define NUM_OF_PERSONS 5

typedef struct Person {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

void print_person(Person *person) {
    printf("Name: %s, Age: %d\n", person->name, person->age);
}

Person *create_person(const char *name, int age) {
    Person *new_person = (Person *)malloc(sizeof(Person));

    if (new_person == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    strcpy(new_person->name, name);
    new_person->age = age;

    return new_person;
}

void destroy_person(Person **person) {
    free(*person);
    *person = NULL;
}

Person **create_persons_array(void) {
    Person **persons = (Person **)calloc(NUM_OF_PERSONS, sizeof(Person *));

    if (persons == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    for (int i = 0; i < NUM_OF_PERSONS; i++) {
        persons[i] = create_person("Person_name_here", i + 1);
        if (persons[i] == NULL) {
            for (int j = 0; j < i; j++) {
                destroy_person(&persons[j]);
            }
            free(persons);
            return NULL;
        }
    }

    return persons;
}

void print_persons_array(Person **persons) {
    for (int i = 0; i < NUM_OF_PERSONS; i++) {
        print_person(persons[i]);
    }
}

int main() {
    Person **persons = create_persons_array();

    if (persons == NULL) {
        printf("Failed to create an array of persons.\n");
        return 1;
    }

    print_persons_array(persons);

    for (int i = 0; i < NUM_OF_PERSONS; i++) {
        destroy_person(&persons[i]);
    }

    free(persons);

    return 0;
}