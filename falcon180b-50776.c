//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 15
#define GREEN_LIGHT_DURATION 30

typedef struct {
    int light;
    int duration;
} TrafficLight;

void initialize(TrafficLight *trafficLight) {
    trafficLight->light = RED_LIGHT;
    trafficLight->duration = RED_LIGHT_DURATION;
}

void changeLight(TrafficLight *trafficLight) {
    if (trafficLight->light == RED_LIGHT) {
        trafficLight->light = YELLOW_LIGHT;
        trafficLight->duration = YELLOW_LIGHT_DURATION;
    } else if (trafficLight->light == YELLOW_LIGHT) {
        trafficLight->light = GREEN_LIGHT;
        trafficLight->duration = GREEN_LIGHT_DURATION;
    } else if (trafficLight->light == GREEN_LIGHT) {
        trafficLight->light = RED_LIGHT;
        trafficLight->duration = RED_LIGHT_DURATION;
    }
}

void printLight(TrafficLight trafficLight) {
    switch (trafficLight.light) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    TrafficLight trafficLight;
    initialize(&trafficLight);

    while (1) {
        changeLight(&trafficLight);
        printLight(trafficLight);
        printf("Duration: %d seconds\n", trafficLight.duration);
        sleep(trafficLight.duration);
    }

    return 0;
}