//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_TIME 10
#define YELLOW_TIME 3
#define RED_TIME 20
#define NUM_LANES 4

// Define the state of the traffic light
typedef enum {
    GREEN,
    YELLOW,
    RED
} TrafficLightState;

// Define the state of the traffic light for each lane
TrafficLightState trafficLightState[NUM_LANES];

// Function to initialize the traffic light state
void initTrafficLight() {
    for (int i = 0; i < NUM_LANES; i++) {
        trafficLightState[i] = RED;
    }
}

// Function to change the traffic light state
void changeTrafficLightState(int lane, TrafficLightState newState) {
    trafficLightState[lane] = newState;
}

// Function to print the current traffic light state
void printTrafficLightState() {
    for (int i = 0; i < NUM_LANES; i++) {
        printf("%s ", trafficLightState[i] == GREEN? "G" : "-");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initTrafficLight();

    while (1) {
        for (int i = 0; i < NUM_LANES; i++) {
            switch (trafficLightState[i]) {
                case GREEN:
                    if (rand() % GREEN_TIME == 0) {
                        changeTrafficLightState(i, YELLOW);
                    }
                    break;
                case YELLOW:
                    if (rand() % YELLOW_TIME == 0) {
                        changeTrafficLightState(i, RED);
                    }
                    break;
                case RED:
                    if (rand() % RED_TIME == 0) {
                        changeTrafficLightState(i, GREEN);
                    }
                    break;
            }
        }
        printTrafficLightState();
        sleep(1);
    }

    return 0;
}