//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 100
#define MAX_DESC_LENGTH 100

typedef struct {
    char description[MAX_DESC_LENGTH];
    int calories;
    float duration; // duration in hours
} Workout;

typedef struct {
    Workout workouts[MAX_WORKOUTS];
    int count;
} FitnessTracker;

void addWorkout(FitnessTracker *tracker);
void displayWorkouts(const FitnessTracker *tracker);
void saveWorkoutsToFile(const FitnessTracker *tracker, const char *filename);
void loadWorkoutsFromFile(FitnessTracker *tracker, const char *filename);
void showMenu();

int main() {
    FitnessTracker tracker = { .count = 0 };
    char filename[] = "workouts.txt";

    loadWorkoutsFromFile(&tracker, filename);

    int choice;
    do {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addWorkout(&tracker);
                break;
            case 2:
                displayWorkouts(&tracker);
                break;
            case 3:
                saveWorkoutsToFile(&tracker, filename);
                printf("Workouts saved to %s\n", filename);
                break;
            case 4:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }

    } while (choice != 4);

    return 0;
}

void addWorkout(FitnessTracker *tracker) {
    if (tracker->count >= MAX_WORKOUTS) {
        printf("Workout limit reached. Cannot add more workouts.\n");
        return;
    }

    Workout newWorkout;

    printf("Enter workout description: ");
    getchar(); // Clear newline character from input buffer
    fgets(newWorkout.description, MAX_DESC_LENGTH, stdin);
    strtok(newWorkout.description, "\n"); // Remove newline at the end

    printf("Enter calories burned: ");
    scanf("%d", &newWorkout.calories);

    printf("Enter workout duration (in hours): ");
    scanf("%f", &newWorkout.duration);

    tracker->workouts[tracker->count] = newWorkout;
    tracker->count++;
    printf("Workout added successfully!\n");
}

void displayWorkouts(const FitnessTracker *tracker) {
    if (tracker->count == 0) {
        printf("No workouts recorded yet.\n");
        return;
    }

    printf("\nWorkout History:\n");
    printf("--------------------------------------\n");
    printf("Description                    Calories  Duration\n");
    printf("--------------------------------------\n");

    for (int i = 0; i < tracker->count; ++i) {
        printf("%-30s %-10d %.2f\n", tracker->workouts[i].description,
               tracker->workouts[i].calories,
               tracker->workouts[i].duration);
    }
    printf("--------------------------------------\n");
}

void saveWorkoutsToFile(const FitnessTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Failed to save workouts");
        return;
    }

    for (int i = 0; i < tracker->count; ++i) {
        fprintf(file, "%s,%d,%.2f\n", tracker->workouts[i].description,
                tracker->workouts[i].calories,
                tracker->workouts[i].duration);
    }

    fclose(file);
}

void loadWorkoutsFromFile(FitnessTracker *tracker, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return; // File does not exist; initialize empty tracker
    }

    while (fscanf(file, " %99[^,],%d,%f\n", 
                  tracker->workouts[tracker->count].description,
                  &tracker->workouts[tracker->count].calories,
                  &tracker->workouts[tracker->count].duration) == 3) {
        tracker->count++;
    }

    fclose(file);
}

void showMenu() {
    printf("\nFitness Tracker Menu:\n");
    printf("1. Add Workout\n");
    printf("2. View Workouts\n");
    printf("3. Save Workouts to File\n");
    printf("4. Exit\n");
}