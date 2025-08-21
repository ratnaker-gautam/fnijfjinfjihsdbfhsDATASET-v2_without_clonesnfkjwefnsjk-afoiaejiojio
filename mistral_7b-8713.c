//MISTRAL-7B DATASET v1.0 Category: Memory management ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    int age;
    float height;
} Person;

void printPerson(Person *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Height: %.2f\n", person->height);
}

Person *createPerson(const char *name, int age, float height) {
    Person *newPerson = (Person *)malloc(sizeof(Person));
    if (newPerson == NULL) {
        perror("Error allocating memory for new person");
        return NULL;
    }

    strncpy(newPerson->name, name, MAX_NAME_LENGTH);
    newPerson->age = age;
    newPerson->height = height;

    return newPerson;
}

void destroyPerson(Person *person) {
    free(person);
}

int main() {
    Person *person1 = createPerson("John Doe", 30, 1.75);
    if (person1 != NULL) {
        printPerson(person1);
        destroyPerson(person1);
    }

    Person *person2 = createPerson("Jane Doe", 25, 1.65);
    if (person2 != NULL) {
        printPerson(person2);
        destroyPerson(person2);
    }

    return 0;
}