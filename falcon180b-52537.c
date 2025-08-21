//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EXERCISES 100
#define MAX_EXERCISE_NAME_LENGTH 50
#define MAX_USER_NAME_LENGTH 50
#define MAX_WORKOUT_NAME_LENGTH 100

typedef struct {
    char name[MAX_EXERCISE_NAME_LENGTH];
    int caloriesBurned;
} Exercise;

typedef struct {
    char name[MAX_USER_NAME_LENGTH];
    int age;
    int weight;
    int height;
} User;

typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    int duration;
    int intensity;
} Workout;

void initializeWorkout(Workout *workout) {
    strcpy(workout->name, "");
    workout->duration = 0;
    workout->intensity = 0;
}

void initializeUser(User *user) {
    strcpy(user->name, "");
    user->age = 0;
    user->weight = 0;
    user->height = 0;
}

void initializeExercise(Exercise *exercise) {
    strcpy(exercise->name, "");
    exercise->caloriesBurned = 0;
}

void addExercise(Exercise *exercise, char *name, int caloriesBurned) {
    strcpy(exercise->name, name);
    exercise->caloriesBurned = caloriesBurned;
}

void addUser(User *user, char *name, int age, int weight, int height) {
    strcpy(user->name, name);
    user->age = age;
    user->weight = weight;
    user->height = height;
}

void addWorkout(Workout *workout, char *name, int duration, int intensity) {
    strcpy(workout->name, name);
    workout->duration = duration;
    workout->intensity = intensity;
}

int calculateCaloriesBurned(int duration, int intensity, int weight) {
    int caloriesBurned = (weight * (intensity * duration)) / 10;
    return caloriesBurned;
}

void printWorkout(Workout *workout) {
    printf("Workout Name: %s\n", workout->name);
    printf("Duration: %d minutes\n", workout->duration);
    printf("Intensity: %d\n", workout->intensity);
    printf("Calories Burned: %d\n", calculateCaloriesBurned(workout->duration, workout->intensity, 0));
}

int main() {
    User user;
    initializeUser(&user);

    Exercise exercise;
    addExercise(&exercise, "Running", 500);

    Workout workout;
    addWorkout(&workout, "Cardio", 30, 5);

    printWorkout(&workout);

    return 0;
}