//Falcon-180B DATASET v1.0 Category: Error handling ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
    bool is_married;
} Person;

void print_person(Person person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Married: %s\n", person.is_married? "Yes" : "No");
}

int main() {
    srand(time(NULL));

    Person person1 = {
       .name = "John",
       .age = rand() % 100,
       .is_married = false
    };

    Person person2 = {
       .name = "Jane",
       .age = rand() % 100,
       .is_married = true
    };

    printf("Person 1:\n");
    print_person(person1);

    printf("\nPerson 2:\n");
    print_person(person2);

    if (strcmp(person1.name, person2.name) == 0) {
        printf("\nError: Persons have the same name!\n");
        return 1;
    }

    if (person1.age > person2.age) {
        printf("\nError: Person 1 is younger than Person 2!\n");
        return 2;
    }

    if (person1.is_married && person2.is_married) {
        printf("\nError: Both persons are married!\n");
        return 3;
    }

    printf("\nNo errors found.\n");
    return 0;
}