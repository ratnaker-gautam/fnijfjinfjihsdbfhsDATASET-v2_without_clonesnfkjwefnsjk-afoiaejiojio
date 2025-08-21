//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a person
typedef struct {
    char* name;
    int age;
    char* occupation;
} Person;

// Function to compare two people based on their age
int compare_age(const void* a, const void* b) {
    const Person* person_a = (const Person*)a;
    const Person* person_b = (const Person*)b;

    if (person_a->age < person_b->age) {
        return -1;
    } else if (person_a->age > person_b->age) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the details of a person
void print_person(const Person* person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Occupation: %s\n", person->occupation);
}

// Main function
int main() {
    // Define the list of people
    Person people[] = {
        {"Romeo", 25, "Nobleman"},
        {"Juliet", 18, "Noblewoman"},
        {"Tybalt", 30, "Swordsman"},
        {"Mercutio", 28, "Friend of Romeo"},
        {"Nurse", 50, "Servant of Juliet"}
    };

    // Sort the list of people by age
    qsort(people, sizeof(people) / sizeof(Person), sizeof(Person), compare_age);

    // Print the sorted list of people
    for (int i = 0; i < sizeof(people) / sizeof(Person); i++) {
        print_person(&people[i]);
    }

    return 0;
}