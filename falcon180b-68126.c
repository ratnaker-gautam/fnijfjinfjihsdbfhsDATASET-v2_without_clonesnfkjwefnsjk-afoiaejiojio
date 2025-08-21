//Falcon-180B DATASET v1.0 Category: System administration ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int age;
} Person;

void addPerson(Person* people, int numPeople, char* name, int age) {
    if (numPeople == MAX_SIZE) {
        printf("Error: Maximum number of people reached.\n");
        return;
    }

    strcpy(people[numPeople].name, name);
    people[numPeople].age = age;
    numPeople++;
}

void removePerson(Person* people, int numPeople, char* name) {
    int i;

    for (i = 0; i < numPeople; i++) {
        if (strcmp(people[i].name, name) == 0) {
            memmove(&people[i], &people[i+1], (numPeople - i - 1) * sizeof(Person));
            numPeople--;
            break;
        }
    }
}

void displayPeople(Person* people, int numPeople) {
    int i;

    for (i = 0; i < numPeople; i++) {
        printf("Name: %s\nAge: %d\n", people[i].name, people[i].age);
    }
}

int main() {
    Person people[MAX_SIZE];
    int numPeople = 0;

    addPerson(people, numPeople, "King Arthur", 42);
    addPerson(people, numPeople, "Merlin", 200);
    addPerson(people, numPeople, "Lancelot", 30);

    displayPeople(people, numPeople);

    removePerson(people, numPeople, "Merlin");

    displayPeople(people, numPeople);

    return 0;
}