//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DAYS 30

typedef struct {
    char date[11]; // "YYYY-MM-DD"
    int steps;
} Day;

typedef struct {
    Day days[MAX_DAYS];
    int count;
    int step_goal;
} FitnessTracker;

void initialize_tracker(FitnessTracker *tracker) {
    tracker->count = 0;
    tracker->step_goal = 10000; // Default step goal
    for (int i = 0; i < MAX_DAYS; i++) {
        strcpy(tracker->days[i].date, "");
        tracker->days[i].steps = 0;
    }
}

void set_step_goal(FitnessTracker *tracker) {
    printf("Enter your new step goal: ");
    scanf("%d", &tracker->step_goal);
    printf("Your new step goal is set to %d steps!\n\n", tracker->step_goal);
}

void add_steps(FitnessTracker *tracker) {
    if (tracker->count >= MAX_DAYS) {
        printf("You've reached the maximum number of logged days!\n");
        return;
    }
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", tracker->days[tracker->count].date);
    printf("Enter the number of steps: ");
    scanf("%d", &tracker->days[tracker->count].steps);
    tracker->count++;
    printf("Steps logged successfully!\n\n");
}

void view_stats(FitnessTracker *tracker) {
    printf("Your Fitness Tracker Stats:\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("Date: %s, Steps: %d\n", tracker->days[i].date, tracker->days[i].steps);
    }
    printf("\nYour step goal is: %d\n", tracker->step_goal);
}

void display_menu() {
    printf("Welcome to your Fitness Tracker!\n");
    printf("1. Add Steps\n");
    printf("2. View Stats\n");
    printf("3. Set Step Goal\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    FitnessTracker tracker;
    initialize_tracker(&tracker);
    int choice;

    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_steps(&tracker);
                break;
            case 2:
                view_stats(&tracker);
                break;
            case 3:
                set_step_goal(&tracker);
                break;
            case 4:
                printf("Thank you for using the Fitness Tracker! Keep moving!\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n\n");
                break;
        }
    }

    return 0;
}