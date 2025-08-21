//Falcon-180B DATASET v1.0 Category: Database querying ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_AGE 120

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

int compare_name(const void *a, const void *b) {
    const Person *person_a = a;
    const Person *person_b = b;

    return strcmp(person_a->name, person_b->name);
}

int compare_age(const void *a, const void *b) {
    const Person *person_a = a;
    const Person *person_b = b;

    return person_a->age - person_b->age;
}

void print_person(const Person *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
}

int main() {
    Person people[] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 40},
        {"Eve", 45},
        {"Frank", 50}
    };

    int num_people = sizeof(people) / sizeof(Person);

    // Sort by name
    qsort(people, num_people, sizeof(Person), compare_name);

    printf("Sorted by name:\n");
    for (int i = 0; i < num_people; i++) {
        print_person(&people[i]);
    }

    // Sort by age
    qsort(people, num_people, sizeof(Person), compare_age);

    printf("\nSorted by age:\n");
    for (int i = 0; i < num_people; i++) {
        print_person(&people[i]);
    }

    return 0;
}