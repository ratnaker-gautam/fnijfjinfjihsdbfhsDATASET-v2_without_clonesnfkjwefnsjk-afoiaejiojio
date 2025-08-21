//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXERCISES 10
#define MAX_DAYS 30

typedef struct {
    char name[30];
    int duration; // in minutes
    int calories; // calories burned
} Exercise;

typedef struct {
    char date[11]; // YYYY-MM-DD
    Exercise exercises[MAX_EXERCISES];
    int exerciseCount;
} DayLog;

typedef struct {
    DayLog logs[MAX_DAYS];
    int dayCount;
} FitnessTracker;

// Function prototypes
void addExercise(FitnessTracker *tracker, const char *date);
void viewLog(FitnessTracker *tracker, const char *date);
void viewSummary(FitnessTracker *tracker);
void initializeTracker(FitnessTracker *tracker);
void cleanBuffer();

// Main function
int main() {
    FitnessTracker myTracker;
    initializeTracker(&myTracker);
    
    int choice;
    char date[11];

    while (1) {
        printf("\n=== Fitness Tracker Menu ===\n");
        printf("1. Add Exercise\n");
        printf("2. View Daily Log\n");
        printf("3. View Summary\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        cleanBuffer();

        switch (choice) {
            case 1:
                printf("Enter date (YYYY-MM-DD): ");
                fgets(date, sizeof(date), stdin);
                strtok(date, "\n");  // remove newline character
                addExercise(&myTracker, date);
                break;
            case 2:
                printf("Enter date (YYYY-MM-DD): ");
                fgets(date, sizeof(date), stdin);
                strtok(date, "\n");
                viewLog(&myTracker, date);
                break;
            case 3:
                viewSummary(&myTracker);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}

// Function implementations
void initializeTracker(FitnessTracker *tracker) {
    tracker->dayCount = 0;
}

void cleanBuffer() {
    while (getchar() != '\n');
}

void addExercise(FitnessTracker *tracker, const char *date) {
    if (tracker->dayCount >= MAX_DAYS) {
        printf("Maximum day limit reached.\n");
        return;
    }

    for (int i = 0; i < tracker->dayCount; i++) {
        if (strcmp(tracker->logs[i].date, date) == 0) {
            if (tracker->logs[i].exerciseCount >= MAX_EXERCISES) {
                printf("Maximum exercises for this date reached.\n");
                return;
            }
            printf("Existing log found for this date. Adding exercise to existing log.\n");
            Exercise *exercise = &tracker->logs[i].exercises[tracker->logs[i].exerciseCount];

            printf("Enter exercise name: ");
            fgets(exercise->name, sizeof(exercise->name), stdin);
            strtok(exercise->name, "\n");  // remove newline character
            
            printf("Enter duration in minutes: ");
            scanf("%d", &exercise->duration);
            cleanBuffer();
            
            printf("Enter calories burned: ");
            scanf("%d", &exercise->calories);
            cleanBuffer();

            tracker->logs[i].exerciseCount++;
            printf("Exercise added successfully!\n");
            return;
        }
    }

    // If no existing log for the date, create a new one
    strcpy(tracker->logs[tracker->dayCount].date, date);
    tracker->logs[tracker->dayCount].exerciseCount = 0;

    Exercise *exercise = &tracker->logs[tracker->dayCount].exercises[0];

    printf("Enter exercise name: ");
    fgets(exercise->name, sizeof(exercise->name), stdin);
    strtok(exercise->name, "\n");
    
    printf("Enter duration in minutes: ");
    scanf("%d", &exercise->duration);
    cleanBuffer();
    
    printf("Enter calories burned: ");
    scanf("%d", &exercise->calories);
    cleanBuffer();

    tracker->logs[tracker->dayCount].exerciseCount++;
    tracker->dayCount++;
    printf("New log created and exercise added successfully!\n");
}

void viewLog(FitnessTracker *tracker, const char *date) {
    for (int i = 0; i < tracker->dayCount; i++) {
        if (strcmp(tracker->logs[i].date, date) == 0) {
            printf("\n=== Log for %s ===\n", date);
            for (int j = 0; j < tracker->logs[i].exerciseCount; j++) {
                printf("Exercise: %s, Duration: %d min, Calories: %d\n",
                       tracker->logs[i].exercises[j].name,
                       tracker->logs[i].exercises[j].duration,
                       tracker->logs[i].exercises[j].calories);
            }
            return;
        }
    }
    printf("No log found for the date: %s\n", date);
}

void viewSummary(FitnessTracker *tracker) {
    printf("\n=== Summary ===\n");
    for (int i = 0; i < tracker->dayCount; i++) {
        printf("Date: %s\n", tracker->logs[i].date);
        int totalDuration = 0;
        int totalCalories = 0;
        for (int j = 0; j < tracker->logs[i].exerciseCount; j++) {
            totalDuration += tracker->logs[i].exercises[j].duration;
            totalCalories += tracker->logs[i].exercises[j].calories;
        }
        printf("Total Duration: %d min, Total Calories Burned: %d\n",
               totalDuration, totalCalories);
    }
}