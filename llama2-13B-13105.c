//LLAMA2-13B DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 20
#define MAX_AGE 100
#define MAX_HEIGHT 200

// Structure to store user information
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float height;
} user_info;

// Function to get user information
void get_user_info(user_info *user) {
    printf("Enter your name: ");
    scanf("%19s", user->name);
    printf("Enter your age: ");
    scanf("%d", &user->age);
    printf("Enter your height: ");
    scanf("%.2f", &user->height);
}

// Function to display user information
void display_user_info(user_info user) {
    printf("Hello, %s! You are %d years old and %.2f meters tall.\n", user.name, user.age, user.height);
}

// Function to calculate and display the user's BMI
void calculate_bmi(user_info user) {
    float bmi = user.height / (user.age * 0.01);
    printf("Your BMI is %.2f\n", bmi);
}

int main() {
    user_info user;

    // Get user information
    get_user_info(&user);

    // Display user information
    display_user_info(user);

    // Calculate and display the user's BMI
    calculate_bmi(user);

    return 0;
}