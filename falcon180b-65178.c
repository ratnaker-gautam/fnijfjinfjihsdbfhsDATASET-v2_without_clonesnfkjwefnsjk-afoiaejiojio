//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 4
#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2

// Function prototypes
void initializeLanes(int lanes[]);
void printLaneStatus(int lane);
int getRandomTime(int min, int max);

int main() {
    int lanes[NUM_LANES];
    int i;

    // Initialize the lanes
    for (i = 0; i < NUM_LANES; i++) {
        lanes[i] = RED_LIGHT;
    }

    // Main loop
    while (1) {
        printf("Current lane statuses:\n");
        for (i = 0; i < NUM_LANES; i++) {
            printLaneStatus(lanes[i]);
        }

        for (i = 0; i < NUM_LANES; i++) {
            lanes[i] = getRandomTime(1, 10);
        }

        sleep(lanes[0]);
    }

    return 0;
}

void initializeLanes(int lanes[]) {
    int i;
    for (i = 0; i < NUM_LANES; i++) {
        lanes[i] = RED_LIGHT;
    }
}

void printLaneStatus(int lane) {
    switch (lane) {
        case RED_LIGHT:
            printf("Lane %d is red\n", lane + 1);
            break;
        case GREEN_LIGHT:
            printf("Lane %d is green\n", lane + 1);
            break;
        case YELLOW_LIGHT:
            printf("Lane %d is yellow\n", lane + 1);
            break;
        default:
            printf("Invalid lane status: %d\n", lane);
    }
}

int getRandomTime(int min, int max) {
    return rand() % (max - min + 1) + min;
}