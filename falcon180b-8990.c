//Falcon-180B DATASET v1.0 Category: Memory management ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure for a person
typedef struct {
    char* name;
    int age;
} Person;

// Function to create a new person
Person* createPerson(char* name, int age) {
    Person* newPerson = (Person*)malloc(sizeof(Person));
    if (newPerson!= NULL) {
        newPerson->name = strdup(name);
        newPerson->age = age;
    }
    return newPerson;
}

// Function to print a person's information
void printPerson(Person* person) {
    if (person!= NULL) {
        printf("Name: %s\n", person->name);
        printf("Age: %d\n", person->age);
    } else {
        printf("Person is NULL\n");
    }
}

// Function to delete a person and free their memory
void deletePerson(Person* person) {
    if (person!= NULL) {
        free(person->name);
        free(person);
        person = NULL;
    }
}

int main() {
    Person* person1 = createPerson("John", 25);
    Person* person2 = createPerson("Jane", 30);

    printPerson(person1);
    printPerson(person2);

    deletePerson(person1);
    deletePerson(person2);

    return 0;
}