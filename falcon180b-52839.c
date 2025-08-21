//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Person;

void create_people(Person *people, int num_people) {
    for (int i = 0; i < num_people; i++) {
        sprintf(people[i].name, "Person %d", i + 1);
        people[i].age = i + 1;
    }
}

int compare_people(const void *a, const void *b) {
    const Person *person_a = (const Person *)a;
    const Person *person_b = (const Person *)b;

    if (person_a->age < person_b->age) {
        return -1;
    } else if (person_a->age > person_b->age) {
        return 1;
    } else {
        return 0;
    }
}

void print_people(Person *people, int num_people) {
    for (int i = 0; i < num_people; i++) {
        printf("%s is %d years old.\n", people[i].name, people[i].age);
    }
}

int main() {
    Person people[MAX_SIZE];
    int num_people = 0;

    create_people(people, MAX_SIZE);
    qsort(people, num_people, sizeof(Person), compare_people);

    int search_age = 0;
    printf("Enter the age to search for: ");
    scanf("%d", &search_age);

    Person *result = bsearch(&(Person){.age = search_age}, people, num_people, sizeof(Person), compare_people);

    if (result!= NULL) {
        printf("Found person: %s\n", result->name);
    } else {
        printf("Person not found.\n");
    }

    return 0;
}