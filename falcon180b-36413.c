//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_SECONDS 20
#define YELLOW_LIGHT_SECONDS 5
#define GREEN_LIGHT_SECONDS 20
#define TOTAL_CYCLE_SECONDS (RED_LIGHT_SECONDS + YELLOW_LIGHT_SECONDS + GREEN_LIGHT_SECONDS)

void trafficLightController(int* currentLight, int* timeRemaining) {
    switch(*currentLight) {
        case 0: // Red light
            *timeRemaining = RED_LIGHT_SECONDS;
            break;
        case 1: // Yellow light
            *timeRemaining = YELLOW_LIGHT_SECONDS;
            break;
        case 2: // Green light
            *timeRemaining = GREEN_LIGHT_SECONDS;
            break;
    }
}

void displayTrafficLight(int currentLight, int timeRemaining) {
    printf("Current light: ");
    switch(currentLight) {
        case 0:
            printf("Red\n");
            break;
        case 1:
            printf("Yellow\n");
            break;
        case 2:
            printf("Green\n");
            break;
    }
    printf("Time remaining: %d seconds\n", timeRemaining);
}

int main() {
    int currentLight = 0;
    int timeRemaining = 0;

    srand(time(NULL));

    while(1) {
        trafficLightController(&currentLight, &timeRemaining);
        displayTrafficLight(currentLight, timeRemaining);

        if(timeRemaining == 0) {
            currentLight = (currentLight + 1) % 3;
            timeRemaining = TOTAL_CYCLE_SECONDS;
        }

        sleep(1);
    }

    return 0;
}