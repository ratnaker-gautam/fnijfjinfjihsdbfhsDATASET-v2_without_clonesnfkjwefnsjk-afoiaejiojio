//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define struct for fitness data
struct fitness_data {
    char name[50];
    int age;
    float weight;
    float height;
    float bmi;
    int steps;
    time_t last_updated;
};

// Function to calculate BMI
float calculate_bmi(float weight, float height) {
    float bmi = weight / (height * height);
    return bmi;
}

// Function to update fitness data
void update_fitness_data(struct fitness_data *user) {
    time_t current_time = time(NULL);
    if (difftime(current_time, user->last_updated) >= 60) { // update every minute
        user->steps++;
        user->last_updated = current_time;
    }
}

// Function to print fitness data
void print_fitness_data(struct fitness_data user) {
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Weight: %f\n", user.weight);
    printf("Height: %f\n", user.height);
    printf("BMI: %f\n", user.bmi);
    printf("Steps: %d\n", user.steps);
    printf("Last updated: %s", ctime(&user.last_updated));
}

int main() {
    struct fitness_data user;

    // Initialize fitness data
    strcpy(user.name, "John Doe");
    user.age = 30;
    user.weight = 80;
    user.height = 1.8;
    user.bmi = calculate_bmi(user.weight, user.height);
    user.steps = 0;
    user.last_updated = time(NULL);

    // Print initial fitness data
    printf("Initial fitness data:\n");
    print_fitness_data(user);

    // Simulate steps and update fitness data every minute
    for (int i = 0; i < 60; i++) {
        update_fitness_data(&user);
        sleep(1);
    }

    // Print final fitness data
    printf("\nFinal fitness data:\n");
    print_fitness_data(user);

    return 0;
}