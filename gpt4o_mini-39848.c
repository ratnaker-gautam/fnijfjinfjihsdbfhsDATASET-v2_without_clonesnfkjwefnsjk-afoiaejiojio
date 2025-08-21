//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_CARS 10
#define NUM_LIGHT_STATES 3
#define TIME_INTERVAL 2

typedef struct {
    int id;
    int position; // 0 = waiting, 1 = moving
} Car;

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLight;

TrafficLight lightState = RED;
Car cars[MAX_CARS];

void initializeCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i].id = i + 1;
        cars[i].position = 0; // All cars start waiting
    }
}

void changeTrafficLight() {
    if (lightState == RED) {
        lightState = GREEN;
    } else if (lightState == GREEN) {
        lightState = YELLOW;
    } else {
        lightState = RED;
    }
}

void moveCars() {
    for (int i = 0; i < MAX_CARS; i++) {
        if (lightState == GREEN && cars[i].position == 0) {
            cars[i].position = 1; // Car starts moving
            printf("Car %d is moving!\n", cars[i].id);
        } else if (lightState == RED && cars[i].position == 1) {
            cars[i].position = 0; // Car finishes moving and stops
            printf("Car %d has stopped at the red light.\n", cars[i].id);
        }
    }
}

void displayTrafficLight() {
    switch (lightState) {
        case RED:
            printf("Traffic Light is RED\n");
            break;
        case YELLOW:
            printf("Traffic Light is YELLOW\n");
            break;
        case GREEN:
            printf("Traffic Light is GREEN\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    initializeCars();

    while (1) {
        displayTrafficLight();
        moveCars();
        changeTrafficLight();
        sleep(TIME_INTERVAL);
        printf("\n");
    }

    return 0;
}