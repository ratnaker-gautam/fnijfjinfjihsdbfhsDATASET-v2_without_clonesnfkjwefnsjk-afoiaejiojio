//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 20
#define YELLOW_LIGHT_DURATION 10
#define GREEN_LIGHT_DURATION 30

void trafficLight(int light) {
    switch(light) {
        case RED_LIGHT:
            printf("Traffic light is red.\n");
            break;
        case YELLOW_LIGHT:
            printf("Traffic light is yellow.\n");
            break;
        case GREEN_LIGHT:
            printf("Traffic light is green.\n");
            break;
        default:
            printf("Invalid traffic light.\n");
            break;
    }
}

void main() {
    srand(time(NULL));
    int light = rand() % 3;

    while(1) {
        trafficLight(light);
        switch(light) {
            case RED_LIGHT:
                printf("Light is red. Waiting for %d seconds...\n", RED_LIGHT_DURATION);
                break;
            case YELLOW_LIGHT:
                printf("Light is yellow. Waiting for %d seconds...\n", YELLOW_LIGHT_DURATION);
                break;
            case GREEN_LIGHT:
                printf("Light is green. Waiting for %d seconds...\n", GREEN_LIGHT_DURATION);
                break;
            default:
                printf("Invalid traffic light.\n");
                break;
        }
        light = (light + 1) % 3;
        sleep(1);
    }

    return 0;
}