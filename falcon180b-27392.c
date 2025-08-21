//Falcon-180B DATASET v1.0 Category: Sorting ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    int age;
} Person;

int compare_by_age(const void *a, const void *b) {
    Person *person_a = (Person *)a;
    Person *person_b = (Person *)b;

    if (person_a->age < person_b->age) {
        return -1;
    } else if (person_a->age > person_b->age) {
        return 1;
    } else {
        return 0;
    }
}

int compare_by_name(const void *a, const void *b) {
    Person *person_a = (Person *)a;
    Person *person_b = (Person *)b;

    return strcmp(person_a->name, person_b->name);
}

void print_people(Person *people, int num_people) {
    for (int i = 0; i < num_people; i++) {
        printf("%s (%d years old)\n", people[i].name, people[i].age);
    }
}

int main() {
    srand(time(NULL));

    // Generate random people
    Person people[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        people[i].age = rand() % 100;
        sprintf(people[i].name, "Person %d", i + 1);
    }

    // Sort by age
    qsort(people, MAX_SIZE, sizeof(Person), compare_by_age);
    printf("Sorted by age:\n");
    print_people(people, MAX_SIZE);

    // Sort by name
    qsort(people, MAX_SIZE, sizeof(Person), compare_by_name);
    printf("\nSorted by name:\n");
    print_people(people, MAX_SIZE);

    return 0;
}