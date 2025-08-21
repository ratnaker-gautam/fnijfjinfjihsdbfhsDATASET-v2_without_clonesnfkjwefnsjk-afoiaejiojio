//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_AGE 120

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Person;

void print_person(Person* person) {
    printf("Name: %s, Age: %d\n", person->name, person->age);
}

int compare_name(const void* a, const void* b) {
    const Person* person_a = (const Person*)a;
    const Person* person_b = (const Person*)b;

    return strcmp(person_a->name, person_b->name);
}

int compare_age(const void* a, const void* b) {
    const Person* person_a = (const Person*)a;
    const Person* person_b = (const Person*)b;

    return person_a->age - person_b->age;
}

int main() {
    Person people[] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 20},
        {"David", 35}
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