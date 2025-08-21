//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DATE_LENGTH 11
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char date[MAX_DATE_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int duration; // in minutes
    int calories; // calories burned
} Workout;

typedef struct {
    Workout workouts[MAX_WORKOUTS];
    int count;
} FitnessTracker;

void addWorkout(FitnessTracker *tracker);
void displayWorkouts(FitnessTracker *tracker);
void findWorkoutByName(FitnessTracker *tracker, const char *name);
void displayStatistics(FitnessTracker *tracker);

int main() {
    FitnessTracker tracker = { .count = 0 };
    int option;

    do {
        printf("\nFitness Tracker Menu:\n");
        printf("1. Add Workout\n");
        printf("2. Display Workouts\n");
        printf("3. Find Workout by Name\n");
        printf("4. Display Statistics\n");
        printf("5. Exit\n");
        printf("Select an option (1-5): ");
        scanf("%d", &option);
        getchar(); // consume newline character

        switch (option) {
            case 1:
                addWorkout(&tracker);
                break;
            case 2:
                displayWorkouts(&tracker);
                break;
            case 3: {
                char name[MAX_NAME_LENGTH];
                printf("Enter workout name to find: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // remove newline
                findWorkoutByName(&tracker, name);
                break;
            }
            case 4:
                displayStatistics(&tracker);
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    } while (option != 5);

    return 0;
}

void addWorkout(FitnessTracker *tracker) {
    if (tracker->count >= MAX_WORKOUTS) {
        printf("Workout limit reached, cannot add more workouts.\n");
        return;
    }

    Workout *w = &tracker->workouts[tracker->count];

    printf("Enter workout name: ");
    fgets(w->name, MAX_NAME_LENGTH, stdin);
    w->name[strcspn(w->name, "\n")] = 0; // remove newline

    printf("Enter date (YYYY-MM-DD): ");
    fgets(w->date, MAX_DATE_LENGTH, stdin);
    w->date[strcspn(w->date, "\n")] = 0; // remove newline

    printf("Enter workout description: ");
    fgets(w->description, MAX_DESCRIPTION_LENGTH, stdin);
    w->description[strcspn(w->description, "\n")] = 0; // remove newline

    printf("Enter duration in minutes: ");
    scanf("%d", &w->duration);
    printf("Enter calories burned: ");
    scanf("%d", &w->calories);
    getchar(); // consume newline character

    tracker->count++;
    printf("Workout added successfully!\n");
}

void displayWorkouts(FitnessTracker *tracker) {
    if (tracker->count == 0) {
        printf("No workouts logged yet.\n");
        return;
    }

    printf("\nLogged Workouts:\n");
    for (int i = 0; i < tracker->count; i++) {
        Workout *w = &tracker->workouts[i];
        printf("Workout %d:\n", i + 1);
        printf("  Name: %s\n", w->name);
        printf("  Date: %s\n", w->date);
        printf("  Description: %s\n", w->description);
        printf("  Duration: %d minutes\n", w->duration);
        printf("  Calories: %d\n", w->calories);
    }
}

void findWorkoutByName(FitnessTracker *tracker, const char *name) {
    int found = 0;

    for (int i = 0; i < tracker->count; i++) {
        Workout *w = &tracker->workouts[i];
        if (strcasecmp(w->name, name) == 0) {
            found = 1;
            printf("Found Workout:\n");
            printf("  Name: %s\n", w->name);
            printf("  Date: %s\n", w->date);
            printf("  Description: %s\n", w->description);
            printf("  Duration: %d minutes\n", w->duration);
            printf("  Calories: %d\n", w->calories);
            break;
        }
    }

    if (!found) {
        printf("Workout with name '%s' not found.\n", name);
    }
}

void displayStatistics(FitnessTracker *tracker) {
    if (tracker->count == 0) {
        printf("No workouts logged yet.\n");
        return;
    }

    int totalDuration = 0;
    int totalCalories = 0;

    for (int i = 0; i < tracker->count; i++) {
        totalDuration += tracker->workouts[i].duration;
        totalCalories += tracker->workouts[i].calories;
    }

    printf("\nTotal Workouts: %d\n", tracker->count);
    printf("Total Time Spent Working Out: %d minutes\n", totalDuration);
    printf("Total Calories Burned: %d\n", totalCalories);
}