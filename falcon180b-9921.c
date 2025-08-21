//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 10
#define MAX_EXERCISES 50
#define MAX_WORKOUT_DAYS 7

typedef struct {
    char name[50];
    int age;
    double weight;
} User;

typedef struct {
    char name[50];
    int caloriesBurned;
} Exercise;

typedef struct {
    int day;
    int month;
    int year;
} Date;

User users[MAX_USERS];
Exercise exercises[MAX_EXERCISES];
Date workoutDays[MAX_WORKOUT_DAYS];

int numUsers = 0;
int numExercises = 0;
int numWorkoutDays = 0;

void addUser() {
    numUsers++;
}

void removeUser() {
    numUsers--;
}

void displayUsers() {
    printf("Users:\n");
    for (int i = 0; i < numUsers; i++) {
        printf("%s, %d years old, %.2f kg\n", users[i].name, users[i].age, users[i].weight);
    }
}

void addExercise() {
    numExercises++;
}

void removeExercise() {
    numExercises--;
}

void displayExercises() {
    printf("Exercises:\n");
    for (int i = 0; i < numExercises; i++) {
        printf("%s, %.0f calories burned\n", exercises[i].name, exercises[i].caloriesBurned);
    }
}

void addWorkoutDay() {
    numWorkoutDays++;
}

void removeWorkoutDay() {
    numWorkoutDays--;
}

void displayWorkoutDays() {
    printf("Workout Days:\n");
    for (int i = 0; i < numWorkoutDays; i++) {
        printf("%d/%d/%d\n", workoutDays[i].day, workoutDays[i].month, workoutDays[i].year);
    }
}

int main() {
    addUser();
    addUser();
    addExercise();
    addExercise();
    addWorkoutDay();
    addWorkoutDay();

    displayUsers();
    displayExercises();
    displayWorkoutDays();

    removeUser();
    removeExercise();
    removeWorkoutDay();

    displayUsers();
    displayExercises();
    displayWorkoutDays();

    return 0;
}