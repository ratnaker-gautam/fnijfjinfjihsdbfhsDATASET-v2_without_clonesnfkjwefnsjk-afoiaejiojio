//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORKOUTS 100
#define MAX_STEPS 1000
#define MAX_DISTANCE 100.0
#define MAX_CALORIES 1000.0

typedef struct {
    char name[50];
    int steps;
    float distance;
    int calories;
    time_t timestamp;
} workout_t;

workout_t workouts[MAX_WORKOUTS];
int num_workouts = 0;

void add_workout(char* name, int steps, float distance, int calories) {
    if (num_workouts >= MAX_WORKOUTS) {
        printf("Error: Maximum number of workouts reached.\n");
        return;
    }

    strcpy(workouts[num_workouts].name, name);
    workouts[num_workouts].steps = steps;
    workouts[num_workouts].distance = distance;
    workouts[num_workouts].calories = calories;
    workouts[num_workouts].timestamp = time(NULL);

    num_workouts++;
}

void print_workout(int index) {
    if (index < 0 || index >= num_workouts) {
        printf("Error: Invalid workout index.\n");
        return;
    }

    printf("Name: %s\n", workouts[index].name);
    printf("Steps: %d\n", workouts[index].steps);
    printf("Distance: %.2f km\n", workouts[index].distance);
    printf("Calories burned: %d\n", workouts[index].calories);
    printf("Timestamp: %s\n\n", ctime(&workouts[index].timestamp));
}

void print_all_workouts() {
    for (int i = 0; i < num_workouts; i++) {
        print_workout(i);
    }
}

int main() {
    add_workout("Morning Run", 5000, 5.0, 300);
    add_workout("Evening Walk", 10000, 10.0, 500);

    print_all_workouts();

    return 0;
}