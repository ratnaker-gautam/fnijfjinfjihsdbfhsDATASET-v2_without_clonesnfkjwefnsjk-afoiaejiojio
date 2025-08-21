//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define data structures
typedef struct {
    int steps;
    int distance;
    int calories;
    int sleep;
} FitnessData;

typedef struct {
    char *name;
    FitnessData data;
} User;

// Define functions
FitnessData calculateFitnessData(User user);
void printFitnessData(FitnessData data);
void saveFitnessData(User user, FitnessData data);

// Main function
int main() {
    // Seed random number generator
    srand(time(NULL));

    // Create users
    User users[3];
    users[0] = (User) {"Alice", {0, 0, 0, 0}};
    users[1] = (User) {"Bob", {0, 0, 0, 0}};
    users[2] = (User) {"Carol", {0, 0, 0, 0}};

    // Calculate fitness data for each user
    for (int i = 0; i < 3; i++) {
        FitnessData data = calculateFitnessData(users[i]);
        printFitnessData(data);
        saveFitnessData(users[i], data);
    }

    return 0;
}

// Calculate fitness data for a user
FitnessData calculateFitnessData(User user) {
    // Get random fitness data
    int steps = rand() % 10000;
    int distance = rand() % 100;
    int calories = rand() % 1000;
    int sleep = rand() % 10;

    // Return fitness data
    FitnessData data = {steps, distance, calories, sleep};
    return data;
}

// Print fitness data
void printFitnessData(FitnessData data) {
    printf("Steps: %d\n", data.steps);
    printf("Distance: %d\n", data.distance);
    printf("Calories: %d\n", data.calories);
    printf("Sleep: %d\n", data.sleep);
}

// Save fitness data
void saveFitnessData(User user, FitnessData data) {
    // Open file
    FILE *file = fopen("fitnessdata.txt", "a");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Write data to file
    fprintf(file, "%s %d %d %d %d\n", user.name, data.steps, data.distance, data.calories, data.sleep);

    // Close file
    fclose(file);
}