//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structures
typedef struct {
    char name[20];
    int age;
    double height;
    double weight;
} Person;

typedef struct {
    Person person;
    int steps;
    int calories;
    int distance;
} FitnessTracker;

// Functions
void printPerson(Person person) {
    printf("Name: %s\n", person.name);
    printf("Age: %d\n", person.age);
    printf("Height: %.2f\n", person.height);
    printf("Weight: %.2f\n", person.weight);
}

void printFitnessTracker(FitnessTracker fitnessTracker) {
    printPerson(fitnessTracker.person);
    printf("Steps: %d\n", fitnessTracker.steps);
    printf("Calories: %d\n", fitnessTracker.calories);
    printf("Distance: %.2f\n", fitnessTracker.distance);
}

int main() {
    // Initialize a FitnessTracker
    FitnessTracker fitnessTracker;
    strcpy(fitnessTracker.person.name, "John Doe");
    fitnessTracker.person.age = 30;
    fitnessTracker.person.height = 1.80;
    fitnessTracker.person.weight = 80.0;
    fitnessTracker.steps = 10000;
    fitnessTracker.calories = 500;
    fitnessTracker.distance = 5.0;

    // Print the FitnessTracker
    printFitnessTracker(fitnessTracker);

    return 0;
}