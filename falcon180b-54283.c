//Falcon-180B DATASET v1.0 Category: Error handling ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char* name;
    int age;
    int height;
    int weight;
} Person;

Person* create_person(const char* name, int age, int height, int weight) {
    Person* person = malloc(sizeof(Person));
    if (person == NULL) {
        fprintf(stderr, "Error: Out of memory\n");
        return NULL;
    }
    person->name = strdup(name);
    if (person->name == NULL) {
        free(person);
        fprintf(stderr, "Error: Out of memory\n");
        return NULL;
    }
    person->age = age;
    person->height = height;
    person->weight = weight;
    return person;
}

void print_person(const Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Height: %d cm\n", person->height);
    printf("Weight: %d kg\n", person->weight);
}

void delete_person(Person* person) {
    free(person->name);
    free(person);
}

int main() {
    Person* person1 = create_person("John", 30, 180, 80);
    if (person1 == NULL) {
        return 1;
    }
    print_person(person1);

    Person* person2 = create_person("Jane", 25, 170, 60);
    if (person2 == NULL) {
        delete_person(person1);
        return 1;
    }
    print_person(person2);

    delete_person(person1);
    delete_person(person2);

    return 0;
}