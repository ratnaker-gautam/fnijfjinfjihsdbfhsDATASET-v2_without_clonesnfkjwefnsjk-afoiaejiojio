//Falcon-180B DATASET v1.0 Category: Database querying ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 100
#define MAX_COLS 100

typedef struct {
    char *name;
    int age;
} Person;

typedef struct {
    char *name;
    int (*compare)(const void *, const void *);
} SortFunc;

int compare_age(const void *a, const void *b) {
    Person *person_a = (Person *)a;
    Person *person_b = (Person *)b;

    if (person_a->age > person_b->age) {
        return 1;
    } else if (person_a->age < person_b->age) {
        return -1;
    } else {
        return 0;
    }
}

void print_person(Person *person) {
    printf("Name: %s, Age: %d\n", person->name, person->age);
}

int main() {
    // Initialize database with sample data
    Person people[MAX_ROWS] = {{"Alice", 25}, {"Bob", 30}, {"Charlie", 20}, {"David", 28}};

    // Sort database by age in ascending order
    qsort(people, MAX_ROWS, sizeof(Person), compare_age);

    // Print sorted database
    printf("Sorted by Age (Ascending):\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        print_person(&people[i]);
    }

    // Sort database by age in descending order
    qsort(people, MAX_ROWS, sizeof(Person), (int (*)(const void *, const void *))compare_age);

    // Print sorted database
    printf("\nSorted by Age (Descending):\n");
    for (int i = 0; i < MAX_ROWS; i++) {
        print_person(&people[i]);
    }

    return 0;
}