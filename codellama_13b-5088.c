//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: standalone
/*
* Fitness Tracker Program
*
* This program tracks the user's physical activity and health data
*
* Author: [Your Name]
* Date: [Current Date]
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_DAYS 365

// Structures
typedef struct {
    int age;
    char gender;
    float height;
    float weight;
    float bmi;
    float activity_level;
    int steps_taken;
    int calories_burned;
    int water_intake;
    int sleep_hours;
} user_data;

typedef struct {
    int day;
    int month;
    int year;
    int steps_taken;
    int calories_burned;
    int water_intake;
    int sleep_hours;
} daily_data;

// Function Prototypes
void initialize_user_data(user_data *user);
void print_user_data(user_data *user);
void update_user_data(user_data *user);
void print_daily_data(daily_data *data);

// Main Function
int main() {
    // Initialize user data
    user_data user;
    initialize_user_data(&user);

    // Print user data
    print_user_data(&user);

    // Update user data
    update_user_data(&user);

    // Print user data
    print_user_data(&user);

    // Initialize daily data
    daily_data data[MAX_DAYS];
    for (int i = 0; i < MAX_DAYS; i++) {
        data[i].day = i;
        data[i].month = 1;
        data[i].year = 2023;
        data[i].steps_taken = 0;
        data[i].calories_burned = 0;
        data[i].water_intake = 0;
        data[i].sleep_hours = 0;
    }

    // Update daily data
    for (int i = 0; i < MAX_DAYS; i++) {
        update_daily_data(&data[i]);
    }

    // Print daily data
    for (int i = 0; i < MAX_DAYS; i++) {
        print_daily_data(&data[i]);
    }

    return 0;
}

// Function Definitions
void initialize_user_data(user_data *user) {
    user->age = 0;
    user->gender = 'M';
    user->height = 0.0;
    user->weight = 0.0;
    user->bmi = 0.0;
    user->activity_level = 0.0;
    user->steps_taken = 0;
    user->calories_burned = 0;
    user->water_intake = 0;
    user->sleep_hours = 0;
}

void print_user_data(user_data *user) {
    printf("Age: %d\n", user->age);
    printf("Gender: %c\n", user->gender);
    printf("Height: %.2f\n", user->height);
    printf("Weight: %.2f\n", user->weight);
    printf("BMI: %.2f\n", user->bmi);
    printf("Activity Level: %.2f\n", user->activity_level);
    printf("Steps Taken: %d\n", user->steps_taken);
    printf("Calories Burned: %d\n", user->calories_burned);
    printf("Water Intake: %d\n", user->water_intake);
    printf("Sleep Hours: %d\n", user->sleep_hours);
}

void update_user_data(user_data *user) {
    // Ask user for data
    printf("Enter age: ");
    scanf("%d", &user->age);
    printf("Enter gender (M/F): ");
    scanf(" %c", &user->gender);
    printf("Enter height (in inches): ");
    scanf("%f", &user->height);
    printf("Enter weight (in pounds): ");
    scanf("%f", &user->weight);
    printf("Enter activity level (1-5): ");
    scanf("%f", &user->activity_level);
    printf("Enter steps taken: ");
    scanf("%d", &user->steps_taken);
    printf("Enter calories burned: ");
    scanf("%d", &user->calories_burned);
    printf("Enter water intake: ");
    scanf("%d", &user->water_intake);
    printf("Enter sleep hours: ");
    scanf("%d", &user->sleep_hours);

    // Calculate BMI
    user->bmi = (user->weight / (user->height * user->height)) * 703;
}

void print_daily_data(daily_data *data) {
    printf("Day: %d\n", data->day);
    printf("Month: %d\n", data->month);
    printf("Year: %d\n", data->year);
    printf("Steps Taken: %d\n", data->steps_taken);
    printf("Calories Burned: %d\n", data->calories_burned);
    printf("Water Intake: %d\n", data->water_intake);
    printf("Sleep Hours: %d\n", data->sleep_hours);
}

void update_daily_data(daily_data *data) {
    // Ask user for data
    printf("Enter steps taken: ");
    scanf("%d", &data->steps_taken);
    printf("Enter calories burned: ");
    scanf("%d", &data->calories_burned);
    printf("Enter water intake: ");
    scanf("%d", &data->water_intake);
    printf("Enter sleep hours: ");
    scanf("%d", &data->sleep_hours);
}