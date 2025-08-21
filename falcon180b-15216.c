//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct for tracking fitness data
typedef struct {
    char name[50];
    int age;
    float weight;
    int steps;
    int calories;
} FitnessData;

// Function for initializing fitness data
void initFitnessData(FitnessData *data) {
    strcpy(data->name, "");
    data->age = 0;
    data->weight = 0.0;
    data->steps = 0;
    data->calories = 0;
}

// Function for setting fitness data
void setFitnessData(FitnessData *data, char *name, int age, float weight, int steps, int calories) {
    strcpy(data->name, name);
    data->age = age;
    data->weight = weight;
    data->steps = steps;
    data->calories = calories;
}

// Function for getting fitness data
void getFitnessData(FitnessData *data, char *name, int *age, float *weight, int *steps, int *calories) {
    strcpy(name, data->name);
    *age = data->age;
    *weight = data->weight;
    *steps = data->steps;
    *calories = data->calories;
}

// Function for updating fitness data
void updateFitnessData(FitnessData *data, int steps, int calories) {
    data->steps += steps;
    data->calories += calories;
}

// Function for displaying fitness data
void displayFitnessData(FitnessData *data) {
    printf("Name: %s\n", data->name);
    printf("Age: %d\n", data->age);
    printf("Weight: %f\n", data->weight);
    printf("Steps: %d\n", data->steps);
    printf("Calories: %d\n", data->calories);
}

// Main function for the fitness tracker program
int main() {
    // Initialize fitness data
    FitnessData data;
    initFitnessData(&data);

    // Set fitness data
    setFitnessData(&data, "John Doe", 25, 75.0, 0, 0);

    // Display fitness data
    printf("Initial fitness data:\n");
    displayFitnessData(&data);

    // Update fitness data
    updateFitnessData(&data, 1000, 50);

    // Display updated fitness data
    printf("\nUpdated fitness data:\n");
    displayFitnessData(&data);

    return 0;
}