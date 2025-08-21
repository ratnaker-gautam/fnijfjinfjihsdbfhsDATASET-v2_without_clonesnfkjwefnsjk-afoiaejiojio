//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to represent a person
struct person {
    char name[20];
    int age;
};

// Define a function to compare two people
int compare_people(const void *a, const void *b) {
    struct person *person_a = (struct person *)a;
    struct person *person_b = (struct person *)b;
    if (person_a->age < person_b->age) {
        return -1;
    } else if (person_a->age > person_b->age) {
        return 1;
    } else {
        return strcmp(person_a->name, person_b->name);
    }
}

int main() {
    // Create an array of people
    struct person people[5] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 20},
        {"David", 35},
        {"Eve", 28}
    };

    // Sort the array of people based on their age
    qsort(people, 5, sizeof(struct person), compare_people);

    // Print the sorted array of people
    for (int i = 0; i < 5; i++) {
        printf("%s %d\n", people[i].name, people[i].age);
    }

    // Add some randomness to the sorting
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        people[i].age += rand() % 10;
    }

    // Re-sort the array of people based on their age
    qsort(people, 5, sizeof(struct person), compare_people);

    // Print the sorted array of people again
    for (int i = 0; i < 5; i++) {
        printf("%s %d\n", people[i].name, people[i].age);
    }

    return 0;
}