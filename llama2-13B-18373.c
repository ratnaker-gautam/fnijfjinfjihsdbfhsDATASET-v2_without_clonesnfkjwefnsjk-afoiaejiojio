//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to hold a person's name and age
typedef struct {
    char name[50];
    int age;
} person_t;

// Function to compare two person structures based on age
int compare_ages(const void *a, const void *b) {
    person_t *person_a = (person_t *)a;
    person_t *person_b = (person_t *)b;
    if (person_a->age < person_b->age) {
        return -1;
    } else if (person_a->age > person_b->age) {
        return 1;
    } else {
        // Names are equal, compare the ages
        return strcmp(person_a->name, person_b->name);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Create an array of people
    person_t people[10] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 20},
        {"David", 35},
        {"Eve", 28},
        {"Frank", 40},
        {"Grace", 22},
        {"Helen", 32},
        {"Ivy", 29}
    };

    // Sort the array of people based on their ages
    qsort(people, 10, sizeof(person_t), compare_ages);

    // Print the sorted array of people
    for (int i = 0; i < 10; i++) {
        printf("%d. %s %d\n", i + 1, people[i].name, people[i].age);
    }

    return 0;
}