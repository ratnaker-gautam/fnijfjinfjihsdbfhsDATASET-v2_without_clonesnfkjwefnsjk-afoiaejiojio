//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXERCISES 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int duration; // duration in minutes
    int calories; // calories burned
} Exercise;

typedef struct {
    Exercise exercises[MAX_EXERCISES];
    int count;
} FitnessTracker;

void initializeTracker(FitnessTracker *tracker) {
    tracker->count = 0;
}

void addExercise(FitnessTracker *tracker, const char *name, int duration, int calories) {
    if (tracker->count >= MAX_EXERCISES) {
        printf("Exercise list is full. Cannot add more exercises.\n");
        return;
    }
    strcpy(tracker->exercises[tracker->count].name, name);
    tracker->exercises[tracker->count].duration = duration;
    tracker->exercises[tracker->count].calories = calories;
    tracker->count++;
    printf("Added exercise: %s, Duration: %d mins, Calories burned: %d\n", name, duration, calories);
}

void displayExercises(const FitnessTracker *tracker) {
    if (tracker->count == 0) {
        printf("No exercises have been recorded yet.\n");
        return;
    }
    printf("Recorded Exercises:\n");
    printf("-------------------------------------------------\n");
    printf("%-20s %-10s %-10s\n", "Exercise Name", "Duration", "Calories");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%-20s %-10d %-10d\n", tracker->exercises[i].name, tracker->exercises[i].duration, tracker->exercises[i].calories);
    }
    printf("-------------------------------------------------\n");
}

void calculateTotalCalories(const FitnessTracker *tracker) {
    int totalCalories = 0;
    for (int i = 0; i < tracker->count; i++) {
        totalCalories += tracker->exercises[i].calories;
    }
    printf("Total calories burned: %d\n", totalCalories);
}

void saveToFile(const FitnessTracker *tracker) {
    FILE *file = fopen("fitness_log.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < tracker->count; i++) {
        fprintf(file, "%s %d %d\n", tracker->exercises[i].name, tracker->exercises[i].duration, tracker->exercises[i].calories);
    }

    fclose(file);
    printf("Exercises saved to 'fitness_log.txt'\n");
}

void loadFromFile(FitnessTracker *tracker) {
    FILE *file = fopen("fitness_log.txt", "r");
    if (!file) {
        printf("No previous workout data found.\n");
        return;
    }

    while (!feof(file) && tracker->count < MAX_EXERCISES) {
        char name[MAX_NAME_LEN];
        int duration, calories;
        if (fscanf(file, "%s %d %d", name, &duration, &calories) == 3) {
            addExercise(tracker, name, duration, calories);
        }
    }

    fclose(file);
    printf("Previous workout data loaded.\n");
}

void displayMenu() {
    printf("\nFitness Tracker Menu:\n");
    printf("1. Add Exercise\n");
    printf("2. Display Recorded Exercises\n");
    printf("3. Calculate Total Calories Burned\n");
    printf("4. Save Exercises to File\n");
    printf("5. Load Exercises from File\n");
    printf("6. Exit\n");
}

int main() {
    FitnessTracker tracker;
    initializeTracker(&tracker);
    loadFromFile(&tracker);

    int choice;
    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char name[MAX_NAME_LEN];
            int duration, calories;
            printf("Enter exercise name: ");
            scanf("%s", name);
            printf("Enter duration in minutes: ");
            scanf("%d", &duration);
            printf("Enter calories burned: ");
            scanf("%d", &calories);
            addExercise(&tracker, name, duration, calories);
        } else if (choice == 2) {
            displayExercises(&tracker);
        } else if (choice == 3) {
            calculateTotalCalories(&tracker);
        } else if (choice == 4) {
            saveToFile(&tracker);
        } else if (choice == 5) {
            loadFromFile(&tracker);
        } else if (choice == 6) {
            printf("Exiting the program. Goodbye!\n");
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}