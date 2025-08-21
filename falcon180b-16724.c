//Falcon-180B DATASET v1.0 Category: Data mining ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a struct for our data
typedef struct {
    char name[50];
    int age;
    float income;
} Person;

// Define a function to compare two Person structs based on age
int compare_age(const void *a, const void *b) {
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

// Define a function to compare two Person structs based on income
int compare_income(const void *a, const void *b) {
    const Person *person_a = (const Person *)a;
    const Person *person_b = (const Person *)b;

    if (person_a->income < person_b->income) {
        return -1;
    } else if (person_a->income > person_b->income) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Initialize our data
    Person data[] = {
        {"Alice", 25, 50000.0},
        {"Bob", 30, 60000.0},
        {"Charlie", 20, 40000.0},
        {"Dave", 35, 70000.0},
        {"Eve", 28, 55000.0},
    };

    // Sort the data by age
    qsort(data, 5, sizeof(Person), compare_age);

    // Print the sorted data
    printf("Sorted by age:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s (%d years old) earns $%.2f\n", data[i].name, data[i].age, data[i].income);
    }

    // Sort the data by income
    qsort(data, 5, sizeof(Person), compare_income);

    // Print the sorted data
    printf("\nSorted by income:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s (%d years old) earns $%.2f\n", data[i].name, data[i].age, data[i].income);
    }

    return 0;
}