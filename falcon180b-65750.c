//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_WORKOUTS 100

// Structure to hold user data
typedef struct {
    char name[50];
    int age;
    float height;
    float weight;
} User;

// Structure to hold workout data
typedef struct {
    char type[50];
    float duration;
    float distance;
    int calories;
} Workout;

// Array to hold user data
User users[MAX_USERS];

// Array to hold workout data
Workout workouts[MAX_WORKOUTS];

// Function to display menu
void displayMenu() {
    printf("Fitness Tracker\n");
    printf("1. Add User\n");
    printf("2. Add Workout\n");
    printf("3. View User Stats\n");
    printf("4. View Workout Stats\n");
    printf("5. Exit\n");
}

// Function to add user
void addUser() {
    int i;
    printf("Enter name: ");
    scanf("%s", users[i].name);
    printf("Enter age: ");
    scanf("%d", &users[i].age);
    printf("Enter height: ");
    scanf("%f", &users[i].height);
    printf("Enter weight: ");
    scanf("%f", &users[i].weight);
}

// Function to add workout
void addWorkout() {
    int i;
    printf("Enter workout type: ");
    scanf("%s", workouts[i].type);
    printf("Enter duration: ");
    scanf("%f", &workouts[i].duration);
    printf("Enter distance: ");
    scanf("%f", &workouts[i].distance);
    printf("Enter calories: ");
    scanf("%d", &workouts[i].calories);
}

// Function to view user stats
void viewUserStats() {
    int i;
    printf("Enter user number: ");
    scanf("%d", &i);
    printf("User Name: %s\n", users[i].name);
    printf("Age: %d\n", users[i].age);
    printf("Height: %f\n", users[i].height);
    printf("Weight: %f\n", users[i].weight);
}

// Function to view workout stats
void viewWorkoutStats() {
    int i;
    printf("Enter workout number: ");
    scanf("%d", &i);
    printf("Workout Type: %s\n", workouts[i].type);
    printf("Duration: %f\n", workouts[i].duration);
    printf("Distance: %f\n", workouts[i].distance);
    printf("Calories: %d\n", workouts[i].calories);
}

int main() {
    int choice, i;
    srand(time(NULL));

    for (i = 0; i < MAX_USERS; i++) {
        users[i].age = rand() % 100;
        users[i].height = rand() % 200;
        users[i].weight = rand() % 100;
    }

    for (i = 0; i < MAX_WORKOUTS; i++) {
        workouts[i].calories = rand() % 500;
    }

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addUser();
                break;

            case 2:
                addWorkout();
                break;

            case 3:
                viewUserStats();
                break;

            case 4:
                viewWorkoutStats();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}