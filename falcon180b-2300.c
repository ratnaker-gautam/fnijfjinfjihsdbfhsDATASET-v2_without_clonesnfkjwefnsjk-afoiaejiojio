//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the duration of each traffic light phase in seconds
#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 30

// Define the number of intersections
#define NUM_INTERSECTIONS 4

// Define the state of each intersection
typedef enum {
    RED_LIGHT = 0,
    YELLOW_LIGHT = 1,
    GREEN_LIGHT = 2
} TrafficLightState;

// Define the current state of each intersection
TrafficLightState intersectionState[NUM_INTERSECTIONS];

// Define the function prototypes
void initializeIntersections();
void updateIntersectionStates();
void printIntersectionStates();

int main() {
    srand(time(NULL));

    // Initialize the intersections
    initializeIntersections();

    // Simulate the traffic light controller
    while (1) {
        updateIntersectionStates();
        printIntersectionStates();
        sleep(1);
    }

    return 0;
}

void initializeIntersections() {
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        intersectionState[i] = RED_LIGHT;
    }
}

void updateIntersectionStates() {
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        switch (intersectionState[i]) {
            case RED_LIGHT:
                intersectionState[i] = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                intersectionState[i] = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                intersectionState[i] = RED_LIGHT;
                break;
        }
    }
}

void printIntersectionStates() {
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        printf("Intersection %d: ", i + 1);
        switch (intersectionState[i]) {
            case RED_LIGHT:
                printf("Red Light\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow Light\n");
                break;
            case GREEN_LIGHT:
                printf("Green Light\n");
                break;
        }
    }
}