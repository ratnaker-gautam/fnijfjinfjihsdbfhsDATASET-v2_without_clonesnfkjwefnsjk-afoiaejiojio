//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a person with name and age
typedef struct {
    char *name;
    int age;
} person_t;

// Function to compare two people by name
int cmp_name(const void *a, const void *b) {
    person_t *p1 = (person_t *)a;
    person_t *p2 = (person_t *)b;
    return strcmp(p1->name, p2->name);
}

// Function to compare two people by age
int cmp_age(const void *a, const void *b) {
    person_t *p1 = (person_t *)a;
    person_t *p2 = (person_t *)b;
    return p1->age - p2->age;
}

// Function to sort a list of people by name
void sort_by_name(person_t *list, int len) {
    qsort(list, len, sizeof(person_t), cmp_name);
}

// Function to sort a list of people by age
void sort_by_age(person_t *list, int len) {
    qsort(list, len, sizeof(person_t), cmp_age);
}

// Main function
int main() {
    person_t list[] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 20},
        {"David", 35},
        {"Eve", 28}
    };
    int len = sizeof(list) / sizeof(list[0]);

    // Sort the list by name
    sort_by_name(list, len);

    // Print the sorted list
    for (int i = 0; i < len; i++) {
        printf("%d. %s (%d years old)\n", i + 1, list[i].name, list[i].age);
    }

    // Sort the list by age
    sort_by_age(list, len);

    // Print the sorted list
    for (int i = 0; i < len; i++) {
        printf("%d. %s (%d years old)\n", i + 1, list[i].name, list[i].age);
    }

    return 0;
}