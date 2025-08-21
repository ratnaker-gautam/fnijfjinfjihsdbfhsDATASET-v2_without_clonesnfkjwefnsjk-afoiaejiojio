//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdint.h>
#include <stdio.h>

#define NUM_LANES 3

typedef enum TrafficLightState {
    STOP,
    YELLOW,
    GREEN
} TrafficLightState_t;

TrafficLightState_t trafficLightState = STOP;

uint16_t timer = 0;

void updateTrafficLight() {
    switch (trafficLightState) {
        case STOP:
            timer = 0;
            trafficLightState = YELLOW;
            break;
        case YELLOW:
            timer++;
            if (timer >= 500) {
                trafficLightState = GREEN;
            }
            break;
        case GREEN:
            timer = 0;
            trafficLightState = STOP;
            break;
    }
}

void main() {
    while (1) {
        updateTrafficLight();

        switch (trafficLightState) {
            case STOP:
                printf("STOP\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
        }

        // Sleep for 1 second
        sleep(1);
    }
}