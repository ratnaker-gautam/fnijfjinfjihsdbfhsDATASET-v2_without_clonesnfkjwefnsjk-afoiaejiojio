//GPT-4o-mini DATASET v1.0 Category: Fitness Tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define our fitness tracker structure
typedef struct {
    char name[50];
    int steps;
    int caloriesBurned;
    float distance; // in kilometers
} FitnessTracker;

// Function prototypes
void welcomeMessage();
void collectUserData(FitnessTracker* tracker);
void displayStats(FitnessTracker tracker);
void simulateActivity(FitnessTracker* tracker);

int main() {
    srand(time(0)); // To generate some randomness

    FitnessTracker myTracker;
    welcomeMessage();
    collectUserData(&myTracker);
    
    printf("\nNow let's shake those legs! (Well, sort of...)\n");
    for (int i = 0; i < 5; i++) {
        simulateActivity(&myTracker);
        displayStats(myTracker);
        // Assuming they need to take a break every round 
        printf("Ahhh... resting time! Perhaps I should grab a donut?\n\n");
    }

    printf("Congratulations! You've completed your fitness mission! Or whatever:\n");
    displayStats(myTracker);

    return 0;
}

void welcomeMessage() {
    printf("========================================\n");
    printf("         Welcome to the Fitness Tracker!\n");
    printf("========================================\n");
    printf("Get ready for a workout! Or maybe a snack...\n");
}

void collectUserData(FitnessTracker* tracker) {
    printf("Please enter your name (or a nickname, we won't judge!): ");
    fgets(tracker->name, sizeof(tracker->name), stdin);
    tracker->name[strcspn(tracker->name, "\n")] = '\0'; // Remove newline

    tracker->steps = 0;
    tracker->caloriesBurned = 0;
    tracker->distance = 0.0f;

    printf("Alright %s, let's track those calories, or at least pretend!\n", tracker->name);
}

void displayStats(FitnessTracker tracker) {
    printf("\n========================================\n");
    printf("       Stats for %s:\n", tracker.name);
    printf("       Steps: %d\n", tracker.steps);
    printf("       Calories Burned: %d\n", tracker.caloriesBurned);
    printf("       Distance covered: %.2f km\n", tracker.distance);
    printf("========================================\n");
}

void simulateActivity(FitnessTracker* tracker) {
    int stepsThisRound = rand() % 500 + 100; // Simulate steps between 100 to 600
    float distanceThisRound = (float)stepsThisRound / 1000; // convert steps to km
    int caloriesThisRound = (int)(distanceThisRound * 70); // Pretend we burn 70 cal/km

    tracker->steps += stepsThisRound;
    tracker->distance += distanceThisRound;
    tracker->caloriesBurned += caloriesThisRound;

    printf("Shuffled %d steps! (Watch out for that banana peel)\n", stepsThisRound);
    printf("You accidentally ran %d meters! (Did you see that squirrel?)\n", stepsThisRound * 1); // 1 step = 1 meter
    printf("Burned off %d calories! (Just enough to justify 1 cookie)\n", caloriesThisRound);
    printf("And trekked a total of %.2f km! (At this rate, we're almost at the fridge)\n", tracker->distance);
}