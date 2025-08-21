//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORKOUTS 100
#define NAME_LEN 30

typedef struct {
    char type[NAME_LEN];
    int duration; // in minutes
    int calories; // burned
} Workout;

typedef struct {
    char name[NAME_LEN];
    int age;
    float weight; // in kg
    float height; // in cm
    Workout workouts[MAX_WORKOUTS];
    int num_workouts;
} FitnessTracker;

void initialize_fitness_tracker(FitnessTracker *tracker, const char *name, int age, float weight, float height) {
    strncpy(tracker->name, name, NAME_LEN);
    tracker->age = age;
    tracker->weight = weight;
    tracker->height = height;
    tracker->num_workouts = 0;
}

void add_workout(FitnessTracker *tracker, const char *type, int duration, int calories) {
    if (tracker->num_workouts < MAX_WORKOUTS) {
        strncpy(tracker->workouts[tracker->num_workouts].type, type, NAME_LEN);
        tracker->workouts[tracker->num_workouts].duration = duration;
        tracker->workouts[tracker->num_workouts].calories = calories;
        tracker->num_workouts++;
        printf("Workout added: %s for %d minutes, burned %d calories.\n", type, duration, calories);
    } else {
        printf("Workout limit reached. Can't add more workouts.\n");
    }
}

void display_workouts(const FitnessTracker *tracker) {
    if (tracker->num_workouts == 0) {
        printf("No workouts recorded yet.\n");
        return;
    }
    
    printf("Workouts for %s:\n", tracker->name);
    for (int i = 0; i < tracker->num_workouts; i++) {
        printf(" %d. %s - Duration: %d min, Calories burned: %d\n", 
                i + 1, tracker->workouts[i].type, tracker->workouts[i].duration, tracker->workouts[i].calories);
    }
}

float calculate_bmi(float weight, float height) {
    height = height / 100; // convert cm to meters
    return weight / (height * height);
}

void display_summary(const FitnessTracker *tracker) {
    float bmi = calculate_bmi(tracker->weight, tracker->height);
    printf("\n----- Fitness Summary for %s -----\n", tracker->name);
    printf("Age: %d years\nWeight: %.2f kg\nHeight: %.2f cm\n", 
            tracker->age, tracker->weight, tracker->height);
    printf("BMI: %.2f\n", bmi);
    display_workouts(tracker);
}

int main() {
    FitnessTracker tracker;
    initialize_fitness_tracker(&tracker, "John Doe", 28, 70.0, 175.0);
    
    int choice, duration, calories;
    char type[NAME_LEN];

    do {
        printf("\n--- Fitness Tracker Menu ---\n");
        printf("1. Add Workout\n");
        printf("2. Display Workouts\n");
        printf("3. Display Summary\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter workout type: ");
                scanf("%s", type);
                printf("Enter duration in minutes: ");
                scanf("%d", &duration);
                printf("Enter calories burned: ");
                scanf("%d", &calories);
                add_workout(&tracker, type, duration, calories);
                break;
            
            case 2:
                display_workouts(&tracker);
                break;

            case 3:
                display_summary(&tracker);
                break;

            case 4:
                printf("Exiting Fitness Tracker. Stay healthy!\n");
                break;

            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 4);
    
    return 0;
}