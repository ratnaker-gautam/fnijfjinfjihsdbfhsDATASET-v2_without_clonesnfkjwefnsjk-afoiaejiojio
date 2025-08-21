//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EXERCISES 10
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    int duration; // in minutes
    int caloriesBurnt;
} Exercise;

typedef struct {
    char userName[MAX_NAME_LEN];
    Exercise exercises[MAX_EXERCISES];
    int exerciseCount;
    int totalCaloriesBurnt;
} FitnessTracker;

void initTracker(FitnessTracker *tracker, const char *userName) {
    strncpy(tracker->userName, userName, MAX_NAME_LEN - 1);
    tracker->userName[MAX_NAME_LEN - 1] = '\0'; // Ensure null termination
    tracker->exerciseCount = 0;
    tracker->totalCaloriesBurnt = 0;
}

void addExercise(FitnessTracker *tracker, const char *name, int duration, int caloriesBurnt) {
    if (tracker->exerciseCount < MAX_EXERCISES) {
        strncpy(tracker->exercises[tracker->exerciseCount].name, name, MAX_NAME_LEN - 1);
        tracker->exercises[tracker->exerciseCount].name[MAX_NAME_LEN - 1] = '\0'; // Ensure null termination
        tracker->exercises[tracker->exerciseCount].duration = duration;
        tracker->exercises[tracker->exerciseCount].caloriesBurnt = caloriesBurnt;

        tracker->totalCaloriesBurnt += caloriesBurnt;
        tracker->exerciseCount++;
        printf("Exercise added: %s, Duration: %d mins, Calories: %d\n", name, duration, caloriesBurnt);
    } else {
        printf("Cannot add more exercises. Maximum limit reached.\n");
    }
}

void displaySummary(FitnessTracker *tracker) {
    printf("Fitness Tracker Summary for %s:\n", tracker->userName);
    printf("Total Exercises: %d\n", tracker->exerciseCount);
    printf("Total Calories Burnt: %d\n", tracker->totalCaloriesBurnt);
    
    for (int i = 0; i < tracker->exerciseCount; i++) {
        printf("Exercise %d: %s, Duration: %d mins, Calories: %d\n", 
               i + 1, tracker->exercises[i].name, tracker->exercises[i].duration, tracker->exercises[i].caloriesBurnt);
    }
}

void shapeShift(FitnessTracker *tracker) {
    char *shapes[] = {"Circle", "Square", "Triangle", "Rectangle", "Pentagon"};
    int randomIndex = rand() % 5;
    printf("Today's workout shape: %s\n", shapes[randomIndex]);
}

int main() {
    srand(time(NULL));

    FitnessTracker tracker;
    char userName[MAX_NAME_LEN];
    
    printf("Enter your name: ");
    fgets(userName, sizeof(userName), stdin);
    userName[strcspn(userName, "\n")] = 0; // Remove newline character

    initTracker(&tracker, userName);

    char exerciseName[MAX_NAME_LEN];
    int duration, calories;

    while (1) {
        printf("Enter an exercise name (or 'exit' to quit): ");
        fgets(exerciseName, sizeof(exerciseName), stdin);
        exerciseName[strcspn(exerciseName, "\n")] = 0; // Remove newline character

        if (strcmp(exerciseName, "exit") == 0) {
            break;
        }

        printf("Enter duration (in minutes): ");
        scanf("%d", &duration);
        printf("Enter calories burnt: ");
        scanf("%d", &calories);
        getchar(); // Consume newline character left over by scanf

        addExercise(&tracker, exerciseName, duration, calories);
        shapeShift(&tracker);
    }

    displaySummary(&tracker);
    return 0;
}