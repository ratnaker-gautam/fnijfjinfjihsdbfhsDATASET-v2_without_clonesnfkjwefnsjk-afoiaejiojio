//Falcon-180B DATASET v1.0 Category: Sorting ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Define a structure to hold our data
typedef struct {
    int age;
    char name[50];
} Person;

// Function to compare two Person structs by age
int compare_age(const void* a, const void* b) {
    const Person* person_a = a;
    const Person* person_b = b;

    if (person_a->age < person_b->age) {
        return -1;
    } else if (person_a->age > person_b->age) {
        return 1;
    } else {
        return 0;
    }
}

// Function to compare two Person structs by name
int compare_name(const void* a, const void* b) {
    const Person* person_a = a;
    const Person* person_b = b;

    return strcmp(person_a->name, person_b->name);
}

int main() {
    // Define our array of Person structs
    Person people[] = {{25, "Alice"}, {30, "Bob"}, {20, "Charlie"}, {35, "Dave"}};

    // Sort the array by age
    qsort(people, sizeof(people) / sizeof(Person), sizeof(Person), compare_age);

    // Print the sorted array
    printf("Sorted by age:\n");
    for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
        printf("%s is %d years old.\n", people[i].name, people[i].age);
    }

    // Sort the array by name
    qsort(people, sizeof(people) / sizeof(Person), sizeof(Person), compare_name);

    // Print the sorted array
    printf("\nSorted by name:\n");
    for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
        printf("%s is %d years old.\n", people[i].name, people[i].age);
    }

    return 0;
}