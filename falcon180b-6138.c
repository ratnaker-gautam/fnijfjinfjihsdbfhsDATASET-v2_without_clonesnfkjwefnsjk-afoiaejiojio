//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORKOUTS 10
#define MAX_WORKOUT_NAME_LENGTH 50
#define MAX_WORKOUT_DURATION 3600

// Struct to hold workout details
typedef struct {
    char name[MAX_WORKOUT_NAME_LENGTH];
    time_t start_time;
    time_t end_time;
    int duration;
} Workout;

// Function to compare workouts based on duration
int compare_workouts(const void *a, const void *b) {
    const Workout *workout_a = (const Workout *)a;
    const Workout *workout_b = (const Workout *)b;

    if (workout_a->duration > workout_b->duration) {
        return -1;
    } else if (workout_a->duration < workout_b->duration) {
        return 1;
    } else {
        return 0;
    }
}

// Function to display workouts in a sorted manner
void display_workouts(Workout workouts[], int num_workouts) {
    qsort(workouts, num_workouts, sizeof(Workout), compare_workouts);

    printf("Workout Name\tDuration\n");
    for (int i = 0; i < num_workouts; i++) {
        printf("%s\t%d seconds\n", workouts[i].name, workouts[i].duration);
    }
}

int main() {
    char input[100];
    Workout workouts[MAX_WORKOUTS];
    int num_workouts = 0;

    // Initialize workouts array with default values
    for (int i = 0; i < MAX_WORKOUTS; i++) {
        strcpy(workouts[i].name, "");
        workouts[i].start_time = 0;
        workouts[i].end_time = 0;
        workouts[i].duration = 0;
    }

    // Main loop to track workouts
    while (1) {
        printf("\nEnter workout name (or type 'display' to view workouts): ");
        scanf("%s", input);

        if (strcmp(input, "display") == 0) {
            display_workouts(workouts, num_workouts);
        } else {
            time_t start_time = time(NULL);

            if (num_workouts >= MAX_WORKOUTS) {
                printf("Maximum number of workouts reached.\n");
            } else {
                strcpy(workouts[num_workouts].name, input);
                workouts[num_workouts].start_time = start_time;
                workouts[num_workouts].end_time = 0;
                workouts[num_workouts].duration = 0;
                num_workouts++;
            }

            printf("Workout started: %s\n", input);
        }
    }

    return 0;
}