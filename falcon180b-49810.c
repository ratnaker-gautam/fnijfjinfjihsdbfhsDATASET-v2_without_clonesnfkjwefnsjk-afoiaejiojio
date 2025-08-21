//Falcon-180B DATASET v1.0 Category: Sorting ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a person
typedef struct {
    char name[50];
    int age;
    float height;
} Person;

// Function to compare two people based on their age
int compare_age(const void *a, const void *b) {
    const Person *p1 = a;
    const Person *p2 = b;
    return (p1->age - p2->age);
}

// Function to compare two people based on their height
int compare_height(const void *a, const void *b) {
    const Person *p1 = a;
    const Person *p2 = b;
    return (p1->height - p2->height);
}

// Function to print a person's information
void print_person(const void *p) {
    const Person *person = p;
    printf("%s is %d years old and %.2f meters tall.\n", person->name, person->age, person->height);
}

// Main function
int main() {
    // Create an array of people
    Person people[] = {{"Alice", 25, 1.65}, {"Bob", 30, 1.80}, {"Charlie", 20, 1.75}, {"David", 28, 1.90}};
    int num_people = sizeof(people) / sizeof(Person);

    // Sort people by age
    qsort(people, num_people, sizeof(Person), compare_age);
    printf("Sorted by age:\n");
    for (int i = 0; i < num_people; i++) {
        print_person(&people[i]);
    }

    // Sort people by height
    qsort(people, num_people, sizeof(Person), compare_height);
    printf("\nSorted by height:\n");
    for (int i = 0; i < num_people; i++) {
        print_person(&people[i]);
    }

    return 0;
}