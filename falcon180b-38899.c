//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    int state = RED;
    bool pedestrian_pressed = false;
    bool emergency_vehicle_detected = false;
    bool emergency_vehicle_passed = false;
    bool pedestrian_crossing = false;
    int pedestrian_timer = 0;
    int emergency_vehicle_timer = 0;

    printf("Welcome to the Linus Torvalds style Traffic Light Controller!\n");
    printf("Initializing...\n");

    srand(time(NULL));

    while(1) {
        printf("Current state: ");
        switch(state) {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
        }

        if(state == RED) {
            printf("Waiting for pedestrian to press button...\n");
            if(rand() % 2 == 0) {
                pedestrian_pressed = true;
            }
        }
        else if(state == YELLOW) {
            printf("Emergency vehicle detected, switching to RED in 3 seconds...\n");
            emergency_vehicle_detected = true;
            emergency_vehicle_timer = 3;
        }
        else if(state == GREEN) {
            printf("Pedestrian crossing, switching to YELLOW in 5 seconds...\n");
            pedestrian_crossing = true;
            pedestrian_timer = 5;
        }

        if(pedestrian_pressed) {
            printf("Pedestrian pressed button, switching to GREEN in 10 seconds...\n");
            state = GREEN;
            pedestrian_pressed = false;
            pedestrian_timer = 10;
        }
        else if(emergency_vehicle_detected) {
            if(emergency_vehicle_timer > 0) {
                emergency_vehicle_timer--;
            }
            else {
                printf("Switching to RED due to emergency vehicle...\n");
                state = RED;
                emergency_vehicle_detected = false;
                emergency_vehicle_passed = false;
            }
        }
        else if(pedestrian_crossing) {
            if(pedestrian_timer > 0) {
                pedestrian_timer--;
            }
            else {
                printf("Switching to YELLOW due to pedestrian crossing...\n");
                state = YELLOW;
                pedestrian_crossing = false;
            }
        }
        else if(emergency_vehicle_passed) {
            printf("Emergency vehicle passed, switching to GREEN in 3 seconds...\n");
            state = GREEN;
            emergency_vehicle_passed = false;
            emergency_vehicle_timer = 3;
        }

        sleep(1);
    }

    return 0;
}