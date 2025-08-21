//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_LANES 4
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

// Function prototypes
void initializeLights(int lights[]);
void printLights(int lights[]);
void updateLights(int lights[], int currentTime);

int main() {
    int lights[NUM_LANES];
    int currentTime = 0;

    initializeLights(lights);

    while (1) {
        currentTime++;
        updateLights(lights, currentTime);
        printLights(lights);
        sleep(1);
    }

    return 0;
}

void initializeLights(int lights[]) {
    for (int i = 0; i < NUM_LANES; i++) {
        lights[i] = RED_LIGHT;
    }
}

void printLights(int lights[]) {
    printf("Current traffic light status:\n");
    for (int i = 0; i < NUM_LANES; i++) {
        switch (lights[i]) {
            case RED_LIGHT:
                printf("Lane %d: Red light\n", i+1);
                break;
            case YELLOW_LIGHT:
                printf("Lane %d: Yellow light\n", i+1);
                break;
            case GREEN_LIGHT:
                printf("Lane %d: Green light\n", i+1);
                break;
            case PEDESTRIAN_LIGHT:
                printf("Lane %d: Pedestrian crossing\n", i+1);
                break;
        }
    }
}

void updateLights(int lights[], int currentTime) {
    for (int i = 0; i < NUM_LANES; i++) {
        switch (lights[i]) {
            case RED_LIGHT:
                if (currentTime >= 10) {
                    lights[i] = YELLOW_LIGHT;
                }
                break;
            case YELLOW_LIGHT:
                if (currentTime >= 15) {
                    lights[i] = GREEN_LIGHT;
                } else if (currentTime >= 5) {
                    lights[i] = RED_LIGHT;
                }
                break;
            case GREEN_LIGHT:
                if (currentTime >= 30) {
                    lights[i] = YELLOW_LIGHT;
                } else if (currentTime >= 20) {
                    lights[i] = PEDESTRIAN_LIGHT;
                }
                break;
            case PEDESTRIAN_LIGHT:
                if (currentTime >= 25) {
                    lights[i] = GREEN_LIGHT;
                } else if (currentTime >= 15) {
                    lights[i] = YELLOW_LIGHT;
                }
                break;
        }
    }
}