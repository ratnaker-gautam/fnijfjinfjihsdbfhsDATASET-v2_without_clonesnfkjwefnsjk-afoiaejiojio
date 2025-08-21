//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define NS 0
#define EW 1

int trafficLightState = RED;
int trafficLightDirection = NS;
int pedestrianLightState = RED;

void changeTrafficLightState() {
    switch(trafficLightState) {
        case RED:
            trafficLightState = GREEN;
            break;
        case GREEN:
            trafficLightState = YELLOW;
            break;
        case YELLOW:
            trafficLightState = RED;
            break;
    }
}

void changePedestrianLightState() {
    switch(pedestrianLightState) {
        case RED:
            pedestrianLightState = GREEN;
            break;
        case GREEN:
            pedestrianLightState = YELLOW;
            break;
        case YELLOW:
            pedestrianLightState = RED;
            break;
    }
}

void changeTrafficLightDirection() {
    if(trafficLightDirection == NS) {
        trafficLightDirection = EW;
    }
    else {
        trafficLightDirection = NS;
    }
}

int main() {
    srand(time(NULL));

    int cycleDuration = rand() % 10 + 5;  // Cycle duration in seconds

    while(1) {
        printf("Current traffic light state: ");
        switch(trafficLightState) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
        }

        printf("Current pedestrian light state: ");
        switch(pedestrianLightState) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
        }

        printf("Current traffic light direction: ");
        if(trafficLightDirection == NS) {
            printf("North-South\n");
        }
        else {
            printf("East-West\n");
        }

        if(trafficLightState == RED) {
            printf("Pedestrians can cross\n");
        }
        else {
            printf("Pedestrians must wait\n");
        }

        sleep(cycleDuration);

        changeTrafficLightState();
        changePedestrianLightState();
        changeTrafficLightDirection();
    }

    return 0;
}