//Falcon-180B DATASET v1.0 Category: Database querying ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_AGE 120
#define MAX_ROWS 1000
#define MAX_COLUMNS 3

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
    char email[MAX_NAME_LEN];
} Person;

int compare_name(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int compare_age(const void *a, const void *b) {
    Person *person_a = *(Person **)a;
    Person *person_b = *(Person **)b;

    if (person_a->age < person_b->age) {
        return -1;
    } else if (person_a->age > person_b->age) {
        return 1;
    } else {
        return 0;
    }
}

int compare_email(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_person(Person *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Email: %s\n", person->email);
}

int main() {
    // Initialize data
    Person people[MAX_ROWS] = {{"Alice", 25, "alice@example.com"},
                               {"Bob", 30, "bob@example.com"},
                               {"Charlie", 35, "charlie@example.com"},
                               {"David", 40, "david@example.com"},
                               {"Eve", 45, "eve@example.com"}};

    int num_people = sizeof(people) / sizeof(Person);

    // Sort by name
    qsort(people, num_people, sizeof(Person), compare_name);

    // Print sorted data
    printf("Sorted by name:\n");
    for (int i = 0; i < num_people; i++) {
        print_person(&people[i]);
    }

    // Sort by age
    qsort(people, num_people, sizeof(Person), compare_age);

    // Print sorted data
    printf("\nSorted by age:\n");
    for (int i = 0; i < num_people; i++) {
        print_person(&people[i]);
    }

    // Sort by email
    qsort(people, num_people, sizeof(Person), compare_email);

    // Print sorted data
    printf("\nSorted by email:\n");
    for (int i = 0; i < num_people; i++) {
        print_person(&people[i]);
    }

    return 0;
}