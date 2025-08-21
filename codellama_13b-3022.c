//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: multivariable
// C Fitness Tracker Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store the user's fitness information
struct User {
    char name[30];
    int age;
    float height;
    float weight;
    float bmi;
    float calories_burned;
    float steps_taken;
    float distance_traveled;
};

// Function to calculate the user's BMI
float calculate_bmi(float weight, float height) {
    return weight / (height * height);
}

// Function to calculate the number of calories burned
float calculate_calories_burned(float steps_taken, float distance_traveled) {
    return steps_taken * 0.05 + distance_traveled * 0.005;
}

// Function to print the user's fitness information
void print_user_info(struct User user) {
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Height: %.2f cm\n", user.height);
    printf("Weight: %.2f kg\n", user.weight);
    printf("BMI: %.2f\n", user.bmi);
    printf("Calories Burned: %.2f\n", user.calories_burned);
    printf("Steps Taken: %.2f\n", user.steps_taken);
    printf("Distance Traveled: %.2f km\n", user.distance_traveled);
}

// Main function
int main() {
    // Declare a User struct and initialize its members
    struct User user = {"John Doe", 30, 175.0, 75.0, 0.0, 0.0, 0.0, 0.0};

    // Calculate the user's BMI and calories burned
    user.bmi = calculate_bmi(user.weight, user.height);
    user.calories_burned = calculate_calories_burned(user.steps_taken, user.distance_traveled);

    // Print the user's fitness information
    print_user_info(user);

    return 0;
}