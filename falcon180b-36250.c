//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WEEKS 4
#define NUM_DAYS_PER_WEEK 7
#define NUM_MINUTES_PER_DAY 1440

struct workoutPlan {
    char name[50];
    int duration;
    int intensity;
};

void printWorkoutPlan(struct workoutPlan w) {
    printf("Name: %s\n", w.name);
    printf("Duration: %d minutes\n", w.duration);
    printf("Intensity: %d\n", w.intensity);
}

void generateRandomWorkoutPlan() {
    struct workoutPlan w;
    w.duration = rand() % 60 + 1;
    w.intensity = rand() % 10 + 1;
    strcpy(w.name, "Random Workout Plan");
    printWorkoutPlan(w);
}

int main() {
    srand(time(NULL));
    int choice;
    do {
        printf("What would you like to do?\n");
        printf("1. Generate a random workout plan\n");
        printf("2. Create your own workout plan\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            generateRandomWorkoutPlan();
            break;
        case 2:
            struct workoutPlan w;
            printf("Enter workout plan name: ");
            scanf("%s", w.name);
            printf("Enter workout plan duration (in minutes): ");
            scanf("%d", &w.duration);
            printf("Enter workout plan intensity (out of 10): ");
            scanf("%d", &w.intensity);
            printWorkoutPlan(w);
            break;
        case 3:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);
    return 0;
}