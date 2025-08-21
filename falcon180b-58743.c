//Falcon-180B DATASET v1.0 Category: Sorting ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of a person
typedef struct {
    char name[50];
    int age;
    float height;
} Person;

// Define the comparison function for sorting by age
int compare_by_age(const void* a, const void* b) {
    Person* person_a = (Person*)a;
    Person* person_b = (Person*)b;

    if (person_a->age < person_b->age) {
        return -1;
    } else if (person_a->age > person_b->age) {
        return 1;
    } else {
        return 0;
    }
}

// Define the comparison function for sorting by height
int compare_by_height(const void* a, const void* b) {
    Person* person_a = (Person*)a;
    Person* person_b = (Person*)b;

    if (person_a->height < person_b->height) {
        return -1;
    } else if (person_a->height > person_b->height) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Create an array of people
    Person people[] = {
        {"Alice", 25, 1.65},
        {"Bob", 30, 1.80},
        {"Charlie", 20, 1.75},
        {"David", 28, 1.90},
        {"Eve", 22, 1.68}
    };

    // Sort the array by age
    qsort(people, sizeof(people) / sizeof(Person), sizeof(Person), compare_by_age);

    // Print the sorted array
    printf("Sorted by age:\n");
    for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
        printf("%s is %d years old and %.2f meters tall.\n", people[i].name, people[i].age, people[i].height);
    }

    // Sort the array by height
    qsort(people, sizeof(people) / sizeof(Person), sizeof(Person), compare_by_height);

    // Print the sorted array
    printf("\nSorted by height:\n");
    for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
        printf("%s is %d years old and %.2f meters tall.\n", people[i].name, people[i].age, people[i].height);
    }

    return 0;
}