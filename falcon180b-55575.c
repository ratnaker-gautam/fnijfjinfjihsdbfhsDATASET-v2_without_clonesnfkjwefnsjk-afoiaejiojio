//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_USER_NUM 100
#define MAX_WORKOUT_NUM 50
#define MAX_WORKOUT_NAME_LEN 50
#define MAX_WORKOUT_TYPE_LEN 50
#define MAX_WORKOUT_DURATION_MIN 1
#define MAX_WORKOUT_DURATION_MAX 480

// User struct
typedef struct {
    char name[MAX_WORKOUT_NAME_LEN];
    int age;
    int gender;
    int weight;
    int height;
} User;

// Workout struct
typedef struct {
    char name[MAX_WORKOUT_NAME_LEN];
    char type[MAX_WORKOUT_TYPE_LEN];
    int duration;
} Workout;

// Fitness tracker struct
typedef struct {
    User user;
    Workout workout;
    time_t start_time;
    time_t end_time;
} FitnessTracker;

int main() {
    User user;
    Workout workout;
    FitnessTracker ft;

    // Initialize user
    strcpy(user.name, "John Doe");
    user.age = 30;
    user.gender = 1;
    user.weight = 80;
    user.height = 180;

    // Initialize workout
    strcpy(workout.name, "Running");
    strcpy(workout.type, "Cardio");
    workout.duration = 30;

    // Initialize fitness tracker
    strcpy(ft.user.name, user.name);
    strcpy(ft.workout.name, workout.name);
    strcpy(ft.workout.type, workout.type);
    ft.workout.duration = workout.duration;

    // Start fitness tracker
    time(&ft.start_time);

    // Simulate workout
    for (int i = 0; i < (workout.duration * 60); i++) {
        printf("Working out...\n");
        sleep(1);
    }

    // End fitness tracker
    time(&ft.end_time);

    // Calculate calories burned
    int calories_burned = (user.weight * 0.0175) * (workout.duration / 60);

    // Print results
    printf("Name: %s\n", user.name);
    printf("Age: %d\n", user.age);
    printf("Gender: %d\n", user.gender);
    printf("Weight: %d kg\n", user.weight);
    printf("Height: %d cm\n", user.height);
    printf("Workout Name: %s\n", ft.workout.name);
    printf("Workout Type: %s\n", ft.workout.type);
    printf("Workout Duration: %d minutes\n", workout.duration);
    printf("Calories Burned: %d\n", calories_burned);

    return 0;
}