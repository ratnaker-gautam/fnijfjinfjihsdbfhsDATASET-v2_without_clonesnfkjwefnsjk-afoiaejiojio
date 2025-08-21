//MISTRAL-7B DATASET v1.0 Category: Fitness Tracker ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_HEART_RATE 200
#define MIN_HEART_RATE 50
#define STEPS_PER_MINUTE 100
#define DISTANCE_PER_STEP 0.0254
#define EXERCISE_DURATION 30

typedef struct {
    char name[50];
    int age;
    double height;
    double weight;
    int heartRate;
    int steps;
    double distance;
    time_t lastWorkout;
} UserData;

void initializeUserData(UserData* userData) {
    strcpy(userData->name, "");
    userData->age = 0;
    userData->height = 0.0;
    userData->weight = 0.0;
    userData->heartRate = 0;
    userData->steps = 0;
    userData->distance = 0.0;
    userData->lastWorkout = time(NULL);
}

void printUserData(UserData userData) {
    printf("\nName: %s\n", userData.name);
    printf("Age: %d\n", userData.age);
    printf("Height: %.2f meters\n", userData.height);
    printf("Weight: %.2f kilograms\n", userData.weight);
    printf("Heart Rate: %d bpm\n", userData.heartRate);
    printf("Steps: %d\n", userData.steps);
    printf("Distance: %.2f kilometers\n", userData.distance);
    printf("Last Workout: %s\n", ctime(&userData.lastWorkout));
}

void calculateHeartRate(UserData* userData) {
    userData->heartRate = rand() % (MAX_HEART_RATE - MIN_HEART_RATE + 1) + MIN_HEART_RATE;
}

void calculateStepsAndDistance(UserData* userData) {
    userData->steps = rand() % 10000 + 1;
    userData->distance += userData->steps * DISTANCE_PER_STEP;
}

void workout(UserData* userData) {
    time_t startWorkout = time(NULL);

    calculateHeartRate(userData);

    for(int i = 0; i < EXERCISE_DURATION; i++) {
        calculateStepsAndDistance(userData);
        sleep(60 / STEPS_PER_MINUTE);
    }

    userData->lastWorkout = time(NULL);
}

int main() {
    UserData userData;
    initializeUserData(&userData);

    printf("Before Workout:\n");
    printUserData(userData);

    workout(&userData);

    printf("\nAfter Workout:\n");
    printUserData(userData);

    return 0;
}