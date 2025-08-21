//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_NAME_LENGTH 50
#define MAX_EXERCISES 10
#define MAX_LOG_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    float weight; // in kg
    float height; // in cm
    char exercise_logs[MAX_EXERCISES][MAX_LOG_LENGTH];
    int exercise_count;
} User;

void displayMenu() {
    printf("\nFitness Tracker Menu:\n");
    printf("1. Add User\n");
    printf("2. Log Exercise\n");
    printf("3. View User Info\n");
    printf("4. Calculate BMI\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

void addUser(User *users, int *user_count) {
    if (*user_count >= MAX_USERS) {
        printf("User limit reached!\n");
        return;
    }
    User new_user;

    printf("Enter name: ");
    scanf(" %[^\n]", new_user.name);
    printf("Enter age: ");
    scanf("%d", &new_user.age);
    printf("Enter weight (kg): ");
    scanf("%f", &new_user.weight);
    printf("Enter height (cm): ");
    scanf("%f", &new_user.height);
    
    new_user.exercise_count = 0;
    users[*user_count] = new_user;
    (*user_count)++;
    printf("User added successfully!\n");
}

void logExercise(User *user) {
    if (user->exercise_count >= MAX_EXERCISES) {
        printf("Exercise log limit reached for %s!\n", user->name);
        return;
    }
    printf("Enter exercise log: ");
    scanf(" %[^\n]", user->exercise_logs[user->exercise_count]);
    user->exercise_count++;
    printf("Exercise logged successfully!\n");
}

void viewUserInfo(User user) {
    printf("\n--- User Info ---\n");
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Weight: %.2f kg\n", user.weight);
    printf("Height: %.2f cm\n", user.height);
    
    printf("Exercise Logs:\n");
    for (int i = 0; i < user.exercise_count; i++) {
        printf("%d. %s\n", i + 1, user.exercise_logs[i]);
    }
}

float calculateBMI(float weight, float height) {
    height /= 100; // convert height to meters
    return weight / (height * height);
}

void calculateBMIMenu(User user) {
    float bmi = calculateBMI(user.weight, user.height);
    printf("BMI for %s: %.2f\n", user.name, bmi);
    if (bmi < 18.5) {
        printf("Status: Underweight\n");
    } else if (bmi >= 18.5 && bmi < 24.9) {
        printf("Status: Normal weight\n");
    } else if (bmi >= 25 && bmi < 29.9) {
        printf("Status: Overweight\n");
    } else {
        printf("Status: Obesity\n");
    }
}

int main() {
    User users[MAX_USERS];
    int user_count = 0;
    int choice;
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addUser(users, &user_count);
                break;
            case 2:
                printf("Select user (0 - %d): ", user_count - 1);
                int user_index;
                scanf("%d", &user_index);
                if (user_index >= 0 && user_index < user_count) {
                    logExercise(&users[user_index]);
                } else {
                    printf("Invalid user selection!\n");
                }
                break;
            case 3:
                printf("Select user (0 - %d): ", user_count - 1);
                scanf("%d", &user_index);
                if (user_index >= 0 && user_index < user_count) {
                    viewUserInfo(users[user_index]);
                } else {
                    printf("Invalid user selection!\n");
                }
                break;
            case 4:
                printf("Select user (0 - %d): ", user_count - 1);
                scanf("%d", &user_index);
                if (user_index >= 0 && user_index < user_count) {
                    calculateBMIMenu(users[user_index]);
                } else {
                    printf("Invalid user selection!\n");
                }
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}