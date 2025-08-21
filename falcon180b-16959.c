//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORKOUT_TYPES 10
#define MAX_WORKOUT_DURATION 60

// Struct to hold workout information
typedef struct {
    char name[50];
    int duration;
    time_t start_time;
    time_t end_time;
} workout_t;

// Struct to hold user information
typedef struct {
    char name[50];
    int age;
    int weight;
    int height;
    double bmi;
    workout_t workout[MAX_WORKOUT_TYPES];
    int num_workouts;
} user_t;

// Function to initialize a user
void init_user(user_t* user) {
    user->num_workouts = 0;
}

// Function to add a workout to a user
void add_workout(user_t* user, char* name, int duration) {
    if (user->num_workouts >= MAX_WORKOUT_TYPES) {
        printf("Cannot add more workouts. Maximum limit reached.\n");
        return;
    }

    workout_t workout;
    strcpy(workout.name, name);
    workout.duration = duration;
    workout.start_time = time(NULL);

    user->workout[user->num_workouts++] = workout;
}

// Function to print user information
void print_user(user_t* user) {
    printf("Name: %s\n", user->name);
    printf("Age: %d\n", user->age);
    printf("Weight: %d\n", user->weight);
    printf("Height: %d\n", user->height);
    printf("BMI: %.2lf\n", user->bmi);
    printf("Workouts:\n");

    for (int i = 0; i < user->num_workouts; i++) {
        printf("  %s - %d minutes\n", user->workout[i].name, user->workout[i].duration);
    }
}

// Function to calculate BMI
double calc_bmi(int weight, int height) {
    double bmi = (double)weight / ((double)height * (double)height);
    return bmi;
}

int main() {
    // Initialize user
    user_t user;
    init_user(&user);

    // Add workouts
    add_workout(&user, "Jogging", 30);
    add_workout(&user, "Swimming", 45);

    // Print user information
    print_user(&user);

    return 0;
}