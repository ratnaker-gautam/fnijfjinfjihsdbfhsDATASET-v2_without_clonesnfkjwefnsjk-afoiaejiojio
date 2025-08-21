//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// Structure to store user information
typedef struct {
    char name[256];
    int age;
    double height;
    double weight;
} User;

// Structure to store exercise information
typedef struct {
    char name[256];
    int duration;
    double distance;
    double calories;
} Exercise;

// Structure to store user exercise information
typedef struct {
    User user;
    Exercise exercise;
} UserExercise;

// Function to calculate calories burned
int calculateCaloriesBurned(Exercise exercise) {
    return exercise.duration * exercise.distance * 20;
}

// Function to add user exercise information
void addUserExercise(User user, Exercise exercise) {
    UserExercise userExercise;
    userExercise.user = user;
    userExercise.exercise = exercise;
    // Add user exercise information to a file
    FILE *fp = fopen("user_exercise.txt", "a");
    fprintf(fp, "%s, %d, %f, %f, %f\n", userExercise.user.name, userExercise.user.age, userExercise.user.height, userExercise.user.weight, userExercise.exercise.name, userExercise.exercise.duration, userExercise.exercise.distance, userExercise.exercise.calories);
    fclose(fp);
}

// Function to display user exercise information
void displayUserExercise(UserExercise userExercise) {
    printf("User: %s\n", userExercise.user.name);
    printf("Age: %d\n", userExercise.user.age);
    printf("Height: %f\n", userExercise.user.height);
    printf("Weight: %f\n", userExercise.user.weight);
    printf("Exercise: %s\n", userExercise.exercise.name);
    printf("Duration: %d\n", userExercise.exercise.duration);
    printf("Distance: %f\n", userExercise.exercise.distance);
    printf("Calories: %f\n", userExercise.exercise.calories);
}

int main() {
    // Create a user
    User user;
    strcpy(user.name, "John Doe");
    user.age = 25;
    user.height = 175.0;
    user.weight = 75.0;

    // Create an exercise
    Exercise exercise;
    strcpy(exercise.name, "Running");
    exercise.duration = 60;
    exercise.distance = 5.0;
    exercise.calories = calculateCaloriesBurned(exercise);

    // Add user exercise information
    addUserExercise(user, exercise);

    // Display user exercise information
    UserExercise userExercise;
    userExercise.user = user;
    userExercise.exercise = exercise;
    displayUserExercise(userExercise);

    return 0;
}