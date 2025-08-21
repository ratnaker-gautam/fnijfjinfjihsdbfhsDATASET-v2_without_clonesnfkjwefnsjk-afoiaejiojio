//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: all-encompassing
// C Fitness Tracker Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the data structure for a user
typedef struct {
    char name[30];
    int age;
    float height;
    float weight;
    float bmi;
    int step_goal;
    int step_count;
} User;

// Function to calculate the BMI of a user
float calculate_bmi(User user) {
    return (user.weight / (user.height * user.height));
}

// Function to update the step count of a user
void update_step_count(User *user, int step_count) {
    user->step_count += step_count;
}

// Function to display the user's information
void display_user_info(User user) {
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Height: %f\n", user.height);
    printf("Weight: %f\n", user.weight);
    printf("BMI: %f\n", user.bmi);
    printf("Step Goal: %d\n", user.step_goal);
    printf("Step Count: %d\n", user.step_count);
}

// Function to log a user's daily step count
void log_daily_step_count(User *user, int step_count) {
    update_step_count(user, step_count);
    printf("Today's step count: %d\n", user->step_count);
}

// Function to calculate the user's progress towards their step goal
float calculate_progress(User user) {
    return (float)user.step_count / user.step_goal;
}

// Function to display the user's progress towards their step goal
void display_progress(User user) {
    float progress = calculate_progress(user);
    printf("Progress: %.2f%%\n", progress * 100);
}

// Main function
int main() {
    // Create a new user
    User user;
    strcpy(user.name, "John Doe");
    user.age = 30;
    user.height = 1.75;
    user.weight = 75;
    user.bmi = calculate_bmi(user);
    user.step_goal = 10000;
    user.step_count = 0;

    // Display the user's information
    display_user_info(user);

    // Log the user's daily step count
    log_daily_step_count(&user, 5000);

    // Display the user's progress towards their step goal
    display_progress(user);

    return 0;
}