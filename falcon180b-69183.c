//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a fitness tracker
typedef struct {
    char name[50];
    int age;
    float weight;
    int steps;
} FitnessTracker;

// Function to initialize a new fitness tracker with default values
void initFitnessTracker(FitnessTracker* ft) {
    strcpy(ft->name, "Unknown");
    ft->age = 0;
    ft->weight = 0;
    ft->steps = 0;
}

// Function to display the current statistics of a fitness tracker
void displayFitnessTracker(FitnessTracker ft) {
    printf("Name: %s\n", ft.name);
    printf("Age: %d\n", ft.age);
    printf("Weight: %f\n", ft.weight);
    printf("Steps: %d\n", ft.steps);
}

// Function to update the steps taken by a user
void updateSteps(FitnessTracker* ft, int steps) {
    ft->steps += steps;
}

// Function to update the weight of a user
void updateWeight(FitnessTracker* ft, float weight) {
    ft->weight = weight;
}

// Function to update the age of a user
void updateAge(FitnessTracker* ft, int age) {
    ft->age = age;
}

// Function to reset all statistics of a fitness tracker
void resetFitnessTracker(FitnessTracker* ft) {
    initFitnessTracker(ft);
}

int main() {
    // Create a new fitness tracker
    FitnessTracker myTracker;
    
    // Initialize the fitness tracker with default values
    initFitnessTracker(&myTracker);
    
    // Display the initial statistics
    displayFitnessTracker(myTracker);
    
    // Update the steps taken
    updateSteps(&myTracker, 1000);
    
    // Display the updated statistics
    displayFitnessTracker(myTracker);
    
    // Update the weight
    updateWeight(&myTracker, 75.5);
    
    // Display the updated statistics
    displayFitnessTracker(myTracker);
    
    // Update the age
    updateAge(&myTracker, 30);
    
    // Display the updated statistics
    displayFitnessTracker(myTracker);
    
    // Reset all statistics
    resetFitnessTracker(&myTracker);
    
    // Display the reset statistics
    displayFitnessTracker(myTracker);
    
    return 0;
}