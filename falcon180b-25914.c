//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 50
#define MAX_AGE 120

// Define the structure of a person
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

// Function to compare two people based on their age
int compare_age(const void *a, const void *b) {
    const Person *person_a = a;
    const Person *person_b = b;

    if (person_a->age < person_b->age) {
        return -1;
    } else if (person_a->age > person_b->age) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print a person's information
void print_person(const Person *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
}

int main() {
    // Initialize an array of people
    Person people[] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 40},
        {"Eve", 45}
    };

    // Sort the array of people by age
    qsort(people, sizeof(people) / sizeof(people[0]), sizeof(people[0]), compare_age);

    // Print the sorted array of people
    printf("Sorted by age:\n");
    for (int i = 0; i < sizeof(people) / sizeof(people[0]); i++) {
        print_person(&people[i]);
    }

    return 0;
}