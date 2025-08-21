//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STEPS 100000
#define MAX_DISTANCE 100000
#define MAX_CALORIES 100000
#define MAX_HEARTRATE 200

typedef struct {
    int steps;
    int distance;
    int calories;
    int heartrate;
} FitnessData;

FitnessData fitnessData = {0};

void updateFitnessData(int steps, int distance, int calories, int heartrate) {
    fitnessData.steps += steps;
    fitnessData.distance += distance;
    fitnessData.calories += calories;
    fitnessData.heartrate += heartrate;
}

void printFitnessData() {
    printf("Steps: %d\n", fitnessData.steps);
    printf("Distance: %d meters\n", fitnessData.distance);
    printf("Calories burned: %d\n", fitnessData.calories);
    printf("Average heart rate: %d bpm\n", fitnessData.heartrate / MAX_STEPS);
}

int main() {
    srand(time(NULL));

    int steps = rand() % MAX_STEPS;
    int distance = steps * 0.8;
    int calories = (int) (distance * 0.0175);
    int heartrate = rand() % MAX_HEARTRATE;

    printf("Starting fitness tracker...\n");
    for (int i = 0; i < MAX_STEPS; i++) {
        updateFitnessData(steps, distance, calories, heartrate);
        printf("Step %d: %d steps, %d meters, %d calories, heart rate %d bpm\n", i + 1, steps, distance, calories, heartrate);
        steps = rand() % MAX_STEPS;
        distance += steps * 0.8;
        calories += (int) (steps * 0.0175);
        heartrate = rand() % MAX_HEARTRATE;
    }

    printFitnessData();

    return 0;
}