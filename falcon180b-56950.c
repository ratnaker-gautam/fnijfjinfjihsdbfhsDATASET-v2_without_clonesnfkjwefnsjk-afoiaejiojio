//Falcon-180B DATASET v1.0 Category: Memory management ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

// A structure to hold information about a person
typedef struct {
    char name[50];
    int age;
    float height;
} Person;

// Function to create a new person
Person* createPerson(char* name, int age, float height) {
    Person* newPerson = (Person*) malloc(sizeof(Person));
    if (newPerson == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }
    strcpy(newPerson->name, name);
    newPerson->age = age;
    newPerson->height = height;
    return newPerson;
}

// Function to print information about a person
void printPerson(Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Height: %.2f\n", person->height);
}

// Function to free memory allocated for a person
void freePerson(Person* person) {
    free(person);
}

int main() {
    Person* john = createPerson("John", 25, 1.8);
    printPerson(john);
    freePerson(john);

    Person* jane = createPerson("Jane", 30, 1.7);
    printPerson(jane);
    freePerson(jane);

    Person* bob = createPerson("Bob", 20, 1.9);
    printPerson(bob);
    freePerson(bob);

    return 0;
}