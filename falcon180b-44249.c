//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3

enum TrafficLightState {
    RED_LIGHT,
    GREEN_LIGHT,
    YELLOW_LIGHT
};

void trafficLightController(enum TrafficLightState state, int duration) {
    switch (state) {
        case RED_LIGHT:
            printf("The traffic light is red. Please stop.\n");
            break;
        case GREEN_LIGHT:
            printf("The traffic light is green. You can go.\n");
            break;
        case YELLOW_LIGHT:
            printf("The traffic light is yellow. Slow down.\n");
            break;
        default:
            break;
    }

    time_t start = time(NULL);
    while (difftime(time(NULL), start) < duration) {
        sleep(1);
    }
}

int main() {
    srand(time(NULL));

    int redLightDuration = rand() % (RED_LIGHT_DURATION + 1) + RED_LIGHT_DURATION;
    int greenLightDuration = rand() % (GREEN_LIGHT_DURATION + 1) + GREEN_LIGHT_DURATION;
    int yellowLightDuration = rand() % (YELLOW_LIGHT_DURATION + 1) + YELLOW_LIGHT_DURATION;

    printf("The traffic light will turn red for %d seconds.\n", redLightDuration);
    trafficLightController(RED_LIGHT, redLightDuration);

    printf("The traffic light will turn green for %d seconds.\n", greenLightDuration);
    trafficLightController(GREEN_LIGHT, greenLightDuration);

    printf("The traffic light will turn yellow for %d seconds.\n", yellowLightDuration);
    trafficLightController(YELLOW_LIGHT, yellowLightDuration);

    return 0;
}