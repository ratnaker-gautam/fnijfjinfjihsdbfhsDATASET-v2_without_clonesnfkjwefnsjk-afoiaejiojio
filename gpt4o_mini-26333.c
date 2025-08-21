//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 100
#define MAX_USERS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char date[11]; // Format: YYYY-MM-DD
    char exercise[30];
    int duration; // duration in minutes
    int caloriesBurned;
} Workout;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    Workout workouts[MAX_WORKOUTS];
    int workoutCount;
} User;

typedef struct {
    User users[MAX_USERS];
    int userCount;
} FitnessTracker;

void initializeFitnessTracker(FitnessTracker *tracker) {
    tracker->userCount = 0;
}

void addUser(FitnessTracker *tracker) {
    if (tracker->userCount >= MAX_USERS) {
        printf("Maximum user limit reached.\n");
        return;
    }

    User newUser;
    printf("Enter name: ");
    scanf("%s", newUser.name);
    printf("Enter age: ");
    scanf("%d", &newUser.age);
    newUser.workoutCount = 0;
    tracker->users[tracker->userCount] = newUser;
    tracker->userCount++;
}

void addWorkout(User *user) {
    if (user->workoutCount >= MAX_WORKOUTS) {
        printf("Maximum workout limit reached for user %s.\n", user->name);
        return;
    }

    Workout newWorkout;
    printf("Enter workout date (YYYY-MM-DD): ");
    scanf("%s", newWorkout.date);
    printf("Enter exercise name: ");
    scanf("%s", newWorkout.exercise);
    printf("Enter duration in minutes: ");
    scanf("%d", &newWorkout.duration);
    printf("Enter calories burned: ");
    scanf("%d", &newWorkout.caloriesBurned);

    user->workouts[user->workoutCount] = newWorkout;
    user->workoutCount++;
}

void displayUserWorkouts(User *user) {
    printf("Workouts for %s:\n", user->name);
    for (int i = 0; i < user->workoutCount; i++) {
        Workout w = user->workouts[i];
        printf("Date: %s | Exercise: %s | Duration: %d min | Calories Burned: %d\n",
               w.date, w.exercise, w.duration, w.caloriesBurned);
    }
}

void viewUserStats(FitnessTracker *tracker) {
    char name[MAX_NAME_LENGTH];
    printf("Enter user name to view stats: ");
    scanf("%s", name);

    for (int i = 0; i < tracker->userCount; i++) {
        if (strcmp(tracker->users[i].name, name) == 0) {
            displayUserWorkouts(&tracker->users[i]);
            return;
        }
    }
    printf("User %s not found.\n", name);
}

void displayAllUsers(FitnessTracker *tracker) {
    printf("Users in the fitness tracker:\n");
    for (int i = 0; i < tracker->userCount; i++) {
        printf("Name: %s | Age: %d\n", tracker->users[i].name, tracker->users[i].age);
    }
}

int main() {
    FitnessTracker tracker;
    initializeFitnessTracker(&tracker);
    int choice;

    while (1) {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Add User\n");
        printf("2. Add Workout\n");
        printf("3. View User Workouts\n");
        printf("4. View All Users\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addUser(&tracker);
                break;
            case 2: {
                char name[MAX_NAME_LENGTH];
                printf("Enter user name to add workout: ");
                scanf("%s", name);
                for (int i = 0; i < tracker.userCount; i++) {
                    if (strcmp(tracker.users[i].name, name) == 0) {
                        addWorkout(&tracker.users[i]);
                        break;
                    }
                }
                break;
            }
            case 3:
                viewUserStats(&tracker);
                break;
            case 4:
                displayAllUsers(&tracker);
                break;
            case 5:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}