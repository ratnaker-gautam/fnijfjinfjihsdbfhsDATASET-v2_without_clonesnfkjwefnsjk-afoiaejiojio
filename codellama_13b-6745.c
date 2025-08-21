//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: genius
/*
* Fitness Tracker
* A genius C program that tracks and calculates the user's fitness.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DATA 100

// Structure to store the user's data
typedef struct {
    char name[50];
    float height;
    float weight;
    float age;
    float daily_steps;
    float daily_calories;
} UserData;

// Function to calculate the user's BMI
float calculate_bmi(float weight, float height) {
    return weight / (height * height);
}

// Function to calculate the user's daily calorie needs
float calculate_daily_calories(float weight, float height, float age) {
    return 1.2 * weight * 24 * age;
}

// Function to calculate the user's daily steps
float calculate_daily_steps(float weight, float height, float age, float daily_calories) {
    return daily_calories / (6.5 * weight);
}

// Function to display the user's data
void display_data(UserData user) {
    printf("Name: %s\n", user.name);
    printf("Height: %f\n", user.height);
    printf("Weight: %f\n", user.weight);
    printf("Age: %f\n", user.age);
    printf("BMI: %f\n", calculate_bmi(user.weight, user.height));
    printf("Daily Calories: %f\n", calculate_daily_calories(user.weight, user.height, user.age));
    printf("Daily Steps: %f\n", calculate_daily_steps(user.weight, user.height, user.age, user.daily_calories));
}

int main() {
    // Declare and initialize the user's data
    UserData user = {"John Doe", 180, 70, 30, 0, 0};

    // Calculate the user's BMI
    user.daily_calories = calculate_daily_calories(user.weight, user.height, user.age);

    // Calculate the user's daily steps
    user.daily_steps = calculate_daily_steps(user.weight, user.height, user.age, user.daily_calories);

    // Display the user's data
    display_data(user);

    return 0;
}