//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
// 200 lines of C code for a futuristic Traffic Light Controller

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5
#define FLASHING_YELLOW 6

int main() {
    int currentState = RED;
    int nextState = GREEN;
    int pedestrianState = PEDESTRIAN_RED;
    int flashTimer = 0;
    int flashDuration = 5; // seconds

    printf("Welcome to the Futuristic Traffic Light Controller!\n");

    while (1) {
        if (currentState == RED) {
            printf("Current state: Red light\n");
            printf("Next state: Green light\n");
        } else if (currentState == GREEN) {
            printf("Current state: Green light\n");
            printf("Next state: Yellow light\n");
        } else if (currentState == YELLOW) {
            printf("Current state: Yellow light\n");
            printf("Next state: Red light\n");
        } else if (currentState == PEDESTRIAN_RED) {
            printf("Current state: Pedestrian red light\n");
            printf("Next state: Pedestrian green light\n");
        } else if (currentState == PEDESTRIAN_GREEN) {
            printf("Current state: Pedestrian green light\n");
            printf("Next state: Pedestrian red light\n");
        } else if (currentState == FLASHING_YELLOW) {
            printf("Current state: Flashing yellow light\n");
            printf("Next state: Red light\n");
        }

        if (flashTimer > 0) {
            printf("Flash timer: %d seconds\n", flashTimer);
            flashTimer--;
        } else {
            switch (nextState) {
                case RED:
                    printf("Switching to red light...\n");
                    currentState = RED;
                    break;
                case GREEN:
                    printf("Switching to green light...\n");
                    currentState = GREEN;
                    break;
                case YELLOW:
                    printf("Switching to yellow light...\n");
                    currentState = YELLOW;
                    break;
                case PEDESTRIAN_RED:
                    printf("Switching to pedestrian red light...\n");
                    currentState = PEDESTRIAN_RED;
                    break;
                case PEDESTRIAN_GREEN:
                    printf("Switching to pedestrian green light...\n");
                    currentState = PEDESTRIAN_GREEN;
                    break;
                case FLASHING_YELLOW:
                    printf("Switching to flashing yellow light...\n");
                    currentState = FLASHING_YELLOW;
                    break;
            }
            nextState = (currentState == RED)? GREEN : (currentState == GREEN)? YELLOW : (currentState == YELLOW)? RED : PEDESTRIAN_RED;
        }

        if (currentState == FLASHING_YELLOW) {
            flashTimer = flashDuration;
        }

        sleep(1);
    }

    return 0;
}