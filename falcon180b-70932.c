//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_INTERVAL 5

void changeLight(int* currentLight, int* nextLight, int interval) {
    if (*currentLight == RED_LIGHT) {
        *nextLight = GREEN_LIGHT;
    } else if (*currentLight == GREEN_LIGHT) {
        *nextLight = YELLOW_LIGHT;
    } else if (*currentLight == YELLOW_LIGHT) {
        *nextLight = RED_LIGHT;
    } else if (*currentLight == PEDESTRIAN_LIGHT) {
        *nextLight = GREEN_LIGHT;
    }

    printf("Current light: %d\n", *currentLight);
    printf("Next light: %d\n", *nextLight);

    sleep(interval);
}

void trafficLightController(int* currentLight, int* nextLight) {
    if (*currentLight == RED_LIGHT) {
        *nextLight = GREEN_LIGHT;
    } else if (*currentLight == GREEN_LIGHT) {
        *nextLight = YELLOW_LIGHT;
    } else if (*currentLight == YELLOW_LIGHT) {
        *nextLight = RED_LIGHT;
    } else if (*currentLight == PEDESTRIAN_LIGHT) {
        *nextLight = GREEN_LIGHT;
    }

    printf("Current light: %d\n", *currentLight);
    printf("Next light: %d\n", *nextLight);

    sleep(LIGHT_INTERVAL);
}

int main(int argc, char** argv) {
    int currentLight = RED_LIGHT;
    int nextLight = GREEN_LIGHT;

    while (1) {
        trafficLightController(&currentLight, &nextLight);
    }

    return 0;
}