//GEMINI-pro DATASET v1.0 Category: Educational ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a custom data type to represent a person
typedef struct {
    char *name;
    int age;
    float height;
} Person;

// Create a function to print the details of a person
void print_person(Person *person) {
    printf("Name: %s\n", person->name);
    printf("Age: %d\n", person->age);
    printf("Height: %.2f\n", person->height);
}

// Create a function to compare two persons based on their age
int compare_persons(const void *a, const void *b) {
    Person *p1 = (Person *)a;
    Person *p2 = (Person *)b;
    return p1->age - p2->age;
}

// Create a function to find the youngest person in an array of persons
Person *find_youngest_person(Person *persons, int num_persons) {
    qsort(persons, num_persons, sizeof(Person), compare_persons);
    return &persons[0];
}

int main() {
    // Create an array of persons
    Person persons[] = {
        {"John Doe", 30, 1.80f},
        {"Jane Doe", 25, 1.65f},
        {"Bob Smith", 40, 1.75f},
        {"Alice Smith", 28, 1.70f},
    };

    // Get the number of persons in the array
    int num_persons = sizeof(persons) / sizeof(Person);

    // Print the details of each person
    for (int i = 0; i < num_persons; i++) {
        print_person(&persons[i]);
    }

    // Find the youngest person in the array
    Person *youngest_person = find_youngest_person(persons, num_persons);

    // Print the details of the youngest person
    printf("The youngest person is:\n");
    print_person(youngest_person);

    return 0;
}