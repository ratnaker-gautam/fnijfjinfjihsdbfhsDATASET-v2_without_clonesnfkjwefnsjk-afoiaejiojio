//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int timer = 0;
    int cycle_time = 10; // seconds
    int pedestrian_cycle_time = 30; // seconds

    while(1) {
        printf("Current state: ");
        switch(state) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
            default:
                printf("Invalid state\n");
        }

        printf("Current pedestrian state: ");
        switch(pedestrian_state) {
            case PEDESTRIAN_RED:
                printf("Pedestrian red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian green\n");
                break;
            default:
                printf("Invalid pedestrian state\n");
        }

        if(state == RED) {
            timer++;
            if(timer == cycle_time) {
                state = YELLOW;
                pedestrian_state = PEDESTRIAN_RED;
                timer = 0;
            }
        } else if(state == YELLOW) {
            timer++;
            if(timer == cycle_time) {
                state = GREEN;
                pedestrian_state = PEDESTRIAN_GREEN;
                timer = 0;
            }
        } else if(state == GREEN) {
            timer++;
            if(timer == cycle_time) {
                state = YELLOW;
                pedestrian_state = PEDESTRIAN_RED;
                timer = 0;
            }
        } else {
            printf("Invalid state\n");
        }

        if(pedestrian_state == PEDESTRIAN_RED) {
            timer++;
            if(timer == pedestrian_cycle_time) {
                pedestrian_state = PEDESTRIAN_GREEN;
                timer = 0;
            }
        } else if(pedestrian_state == PEDESTRIAN_GREEN) {
            timer++;
            if(timer == pedestrian_cycle_time) {
                pedestrian_state = PEDESTRIAN_RED;
                timer = 0;
            }
        } else {
            printf("Invalid pedestrian state\n");
        }

        sleep(1);
    }

    return 0;
}