//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define EMERGENCY 5
#define PEDESTRIAN_TIME 10
#define RED_YELLOW_TIME 3
#define YELLOW_GREEN_TIME 3
#define GREEN_RED_TIME 10
#define EMERGENCY_TIME 30

int main() {
    int current_state = RED;
    int pedestrian_state = 0;
    int emergency_state = 0;

    while (1) {
        printf("Current state: ");
        switch (current_state) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
            case PEDESTRIAN:
                printf("Pedestrian\n");
                break;
            case EMERGENCY:
                printf("Emergency\n");
                break;
            default:
                printf("Invalid state\n");
        }

        if (current_state == RED) {
            printf("Waiting for %d seconds...\n", RED_YELLOW_TIME);
            sleep(RED_YELLOW_TIME);
            current_state = YELLOW;
        } else if (current_state == YELLOW) {
            printf("Waiting for %d seconds...\n", YELLOW_GREEN_TIME);
            sleep(YELLOW_GREEN_TIME);
            current_state = GREEN;
        } else if (current_state == GREEN) {
            printf("Waiting for %d seconds...\n", GREEN_RED_TIME);
            sleep(GREEN_RED_TIME);
            current_state = RED;
        } else if (current_state == PEDESTRIAN) {
            printf("Waiting for %d seconds...\n", PEDESTRIAN_TIME);
            sleep(PEDESTRIAN_TIME);
            current_state = GREEN;
        } else if (current_state == EMERGENCY) {
            printf("Waiting for %d seconds...\n", EMERGENCY_TIME);
            sleep(EMERGENCY_TIME);
            current_state = RED;
        }
    }

    return 0;
}