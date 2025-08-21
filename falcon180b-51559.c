//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3
#define NUM_LIGHTS 4
#define INTERSECTION_WAIT_TIME 10

void initializeLights(int* lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i] = RED;
    }
}

void printLights(int* lights) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        if (lights[i] == RED) {
            printf("R");
        } else if (lights[i] == YELLOW) {
            printf("Y");
        } else if (lights[i] == GREEN) {
            printf("G");
        } else if (lights[i] == PEDESTRIAN) {
            printf("P");
        }
    }
    printf("\n");
}

void changeLight(int* lights, int lightNumber, int newLight) {
    lights[lightNumber] = newLight;
}

int main() {
    srand(time(NULL));
    int lights[NUM_LIGHTS] = {0};
    initializeLights(lights);

    while (1) {
        printLights(lights);

        int lightNumber = rand() % NUM_LIGHTS;
        int newLight = rand() % NUM_LIGHTS;

        if (lights[lightNumber] == RED && newLight == GREEN) {
            changeLight(lights, lightNumber, GREEN);
        } else if (lights[lightNumber] == GREEN && newLight == YELLOW) {
            changeLight(lights, lightNumber, YELLOW);
        } else if (lights[lightNumber] == YELLOW && newLight == RED) {
            changeLight(lights, lightNumber, RED);
        } else if (lights[lightNumber] == PEDESTRIAN && newLight == GREEN) {
            changeLight(lights, lightNumber, GREEN);
        }

        sleep(INTERSECTION_WAIT_TIME);
    }

    return 0;
}