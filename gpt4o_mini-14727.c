//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold user information
typedef struct {
    char name[50];
    int age;
    float weight; // in kilograms
    float height; // in meters
    int steps;
    float calories;
} User;

// Function to create a new user
User createUser(const char *name, int age, float weight, float height) {
    User user;
    strncpy(user.name, name, sizeof(user.name) - 1);
    user.age = age;
    user.weight = weight;
    user.height = height;
    user.steps = 0;
    user.calories = 0.0f;
    return user;
}

// Function to add steps
void addSteps(User *user, int steps) {
    user->steps += steps;
    // Assuming average calorie burn per step
    user->calories += steps * 0.04;
}

// Function to print user details
void printUserDetails(const User *user) {
    printf("====== User Details ======\n");
    printf("Name: %s\n", user->name);
    printf("Age: %d\n", user->age);
    printf("Weight: %.2f kg\n", user->weight);
    printf("Height: %.2f m\n", user->height);
    printf("Steps Taken: %d\n", user->steps);
    printf("Calories Burned: %.2f\n", user->calories);
    printf("==========================\n");
}

// Function to set user configuration
void configureSettings(User *user) {
    char name[50];
    int age;
    float weight, height;

    printf("Configure User Settings:\n");
    printf("Enter name: ");
    scanf(" %[^\n]", name);
    printf("Enter age: ");
    scanf("%d", &age);
    printf("Enter weight (kg): ");
    scanf("%f", &weight);
    printf("Enter height (m): ");
    scanf("%f", &height);
    
    *user = createUser(name, age, weight, height);
}

// Function to display the menu
void displayMenu() {
    printf("\n===== Fitness Tracker Menu =====\n");
    printf("1. Add Steps\n");
    printf("2. View User Details\n");
    printf("3. Configure User Settings\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

// Main function
int main() {
    User user = createUser("Default User", 25, 70.0f, 1.75f);
    int choice, steps;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter number of steps to add: ");
                scanf("%d", &steps);
                addSteps(&user, steps);
                printf("Successfully added %d steps.\n", steps);
                break;
            case 2:
                printUserDetails(&user);
                break;
            case 3:
                configureSettings(&user);
                break;
            case 4:
                printf("Exiting program. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }
    
    return 0;
}