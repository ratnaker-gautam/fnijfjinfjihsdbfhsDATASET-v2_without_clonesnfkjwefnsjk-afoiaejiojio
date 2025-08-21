//Falcon-180B DATASET v1.0 Category: Memory management ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100
#define TRUE 1
#define FALSE 0

typedef struct {
    char *name;
    int age;
} Person;

void init_person(Person *person) {
    person->name = NULL;
    person->age = 0;
}

void destroy_person(Person *person) {
    free(person->name);
    person->name = NULL;
    person->age = 0;
}

int main() {
    Person *people = (Person *)malloc(SIZE * sizeof(Person));
    if (people == NULL) {
        printf("Error: could not allocate memory for people.\n");
        return 1;
    }

    for (int i = 0; i < SIZE; i++) {
        init_person(&people[i]);
    }

    char input[100];
    while (1) {
        printf("Enter a name (or type 'quit' to exit): ");
        scanf("%s", input);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        Person *person = &people[0];
        for (int i = 0; i < SIZE; i++) {
            if (person->name == NULL) {
                person->name = strdup(input);
                person->age = rand() % 100;
                printf("Person %d created with name %s and age %d.\n", i, person->name, person->age);
                break;
            }
            person++;
        }
    }

    free(people);
    return 0;
}