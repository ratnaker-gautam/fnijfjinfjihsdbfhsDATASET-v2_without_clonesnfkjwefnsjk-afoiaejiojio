//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

#define INTERSECTION_SIZE 4
#define PEDESTRIAN_CROSSING_TIME 10

typedef struct {
    int state;
    int countdown;
} TrafficLight;

TrafficLight lights[INTERSECTION_SIZE];

void initializeLights() {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        lights[i].state = RED;
        lights[i].countdown = 0;
    }
}

void changeLights() {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        if (lights[i].state == RED) {
            lights[i].state = GREEN;
        } else if (lights[i].state == GREEN) {
            lights[i].state = YELLOW;
        } else if (lights[i].state == YELLOW) {
            lights[i].state = RED;
        }
    }
}

void printLights() {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        if (lights[i].state == RED) {
            printf(" %d ", RED);
        } else if (lights[i].state == YELLOW) {
            printf(" %d ", YELLOW);
        } else if (lights[i].state == GREEN) {
            printf(" %d ", GREEN);
        }
    }
}

void pedestrianCrossing() {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        if (lights[i].state == GREEN) {
            lights[i].state = PEDESTRIAN_RED;
        } else if (lights[i].state == YELLOW) {
            lights[i].state = PEDESTRIAN_GREEN;
        }
    }
}

int main() {
    srand(time(NULL));
    initializeLights();

    while (1) {
        changeLights();
        printLights();
        printf("\n");
        pedestrianCrossing();
        usleep(1000000); // 1 second delay
    }

    return 0;
}