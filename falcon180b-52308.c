//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10 // seconds
#define YELLOW_LIGHT_DURATION 3 // seconds
#define GREEN_LIGHT_DURATION 15 // seconds
#define TOTAL_LIGHT_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

enum TrafficLightState {
    RED_LIGHT = 0,
    YELLOW_LIGHT = 1,
    GREEN_LIGHT = 2
};

void trafficLightController(int duration) {
    enum TrafficLightState currentState = RED_LIGHT;
    time_t startTime = time(NULL);

    while (difftime(time(NULL), startTime) < duration) {
        switch (currentState) {
            case RED_LIGHT:
                printf("Red light is on.\n");
                sleep(RED_LIGHT_DURATION);
                currentState = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                sleep(YELLOW_LIGHT_DURATION);
                currentState = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                sleep(GREEN_LIGHT_DURATION);
                currentState = RED_LIGHT;
                break;
        }
    }
}

int main(int argc, char *argv[]) {
    int duration = TOTAL_LIGHT_DURATION;

    srand(time(NULL));
    int randomDuration = rand() % (duration / 2) + duration / 2;

    printf("Traffic light controller starting...\n");
    trafficLightController(randomDuration);

    return 0;
}