//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ACTIVITIES 10
#define MAX_STEPS 10000
#define MAX_DISTANCE 1000
#define MAX_CALORIES 1000

typedef struct {
    char name[50];
    int steps;
    double distance;
    int calories;
} Activity;

typedef struct {
    int num_activities;
    Activity activities[MAX_ACTIVITIES];
} FitnessTracker;

void init_fitness_tracker(FitnessTracker* tracker) {
    tracker->num_activities = 0;
}

void add_activity(FitnessTracker* tracker, const char* name, int steps, double distance, int calories) {
    if (tracker->num_activities >= MAX_ACTIVITIES) {
        printf("Error: Too many activities.\n");
        return;
    }

    strcpy(tracker->activities[tracker->num_activities].name, name);
    tracker->activities[tracker->num_activities].steps = steps;
    tracker->activities[tracker->num_activities].distance = distance;
    tracker->activities[tracker->num_activities].calories = calories;

    tracker->num_activities++;
}

void print_summary(FitnessTracker* tracker) {
    printf("Summary:\n");
    printf("Total activities: %d\n", tracker->num_activities);
    printf("Total steps: %d\n", tracker->activities[0].steps);
    printf("Total distance: %.2f km\n", tracker->activities[0].distance / 1000);
    printf("Total calories burned: %d\n", tracker->activities[0].calories);
}

int main() {
    FitnessTracker tracker;
    init_fitness_tracker(&tracker);

    int choice;
    while (1) {
        printf("Menu:\n");
        printf("1. Add activity\n");
        printf("2. Print summary\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[50];
            int steps;
            double distance;
            int calories;

            printf("Enter activity name: ");
            scanf("%s", name);

            printf("Enter number of steps: ");
            scanf("%d", &steps);

            printf("Enter distance in meters: ");
            scanf("%lf", &distance);

            printf("Enter calories burned: ");
            scanf("%d", &calories);

            add_activity(&tracker, name, steps, distance, calories);
            break;

        case 2:
            print_summary(&tracker);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}