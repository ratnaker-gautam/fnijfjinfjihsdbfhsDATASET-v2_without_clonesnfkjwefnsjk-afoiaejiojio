//Falcon-180B DATASET v1.0 Category: Sorting ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a person
typedef struct {
    char name[50];
    int age;
    float height;
} Person;

// Function to compare two people based on their age
int compareAge(const void *a, const void *b) {
    Person *p1 = (Person *)a;
    Person *p2 = (Person *)b;
    if (p1->age < p2->age) {
        return -1;
    } else if (p1->age > p2->age) {
        return 1;
    } else {
        return 0;
    }
}

// Function to compare two people based on their height
int compareHeight(const void *a, const void *b) {
    Person *p1 = (Person *)a;
    Person *p2 = (Person *)b;
    if (p1->height < p2->height) {
        return -1;
    } else if (p1->height > p2->height) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the sorted list of people
void printList(Person *people, int numPeople) {
    for (int i = 0; i < numPeople; i++) {
        printf("%s %d %.2f\n", people[i].name, people[i].age, people[i].height);
    }
}

int main() {
    // Initialize the list of people
    Person people[10] = {
        {"Alice", 25, 1.70},
        {"Bob", 30, 1.80},
        {"Charlie", 20, 1.60},
        {"David", 28, 1.75},
        {"Eve", 22, 1.65},
        {"Frank", 35, 1.85},
        {"Grace", 27, 1.72},
        {"Heidi", 29, 1.68},
        {"Ivan", 31, 1.83},
        {"Judy", 24, 1.63}
    };
    int numPeople = 10;

    // Sort the list based on age
    qsort(people, numPeople, sizeof(Person), compareAge);
    printf("Sorted by age:\n");
    printList(people, numPeople);

    // Sort the list based on height
    qsort(people, numPeople, sizeof(Person), compareHeight);
    printf("\nSorted by height:\n");
    printList(people, numPeople);

    return 0;
}