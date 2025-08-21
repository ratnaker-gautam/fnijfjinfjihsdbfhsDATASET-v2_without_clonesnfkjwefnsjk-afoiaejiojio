//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int timer = 0;
    int timer_pedestrian = 0;

    while(1) {
        system("clear");
        printf("Traffic Light Controller\n");
        printf("State: ");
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
                printf("Error\n");
        }
        printf("Pedestrian State: ");
        switch(pedestrian_state) {
            case PEDESTRIAN_RED:
                printf("Red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Green\n");
                break;
            default:
                printf("Error\n");
        }
        printf("Timer: %d\n", timer);
        printf("Pedestrian Timer: %d\n", timer_pedestrian);

        if(state == RED) {
            if(timer >= 30) {
                state = YELLOW;
                timer = 0;
                pedestrian_state = PEDESTRIAN_RED;
                timer_pedestrian = 0;
            } else {
                timer++;
            }
        } else if(state == YELLOW) {
            if(timer >= 5) {
                state = RED;
                timer = 0;
                pedestrian_state = PEDESTRIAN_RED;
                timer_pedestrian = 0;
            } else {
                timer++;
            }
        } else if(state == GREEN) {
            if(timer >= 30) {
                state = YELLOW;
                timer = 0;
                pedestrian_state = PEDESTRIAN_GREEN;
                timer_pedestrian = 0;
            } else {
                timer++;
            }
        }

        if(pedestrian_state == PEDESTRIAN_RED) {
            if(timer_pedestrian >= 30) {
                pedestrian_state = PEDESTRIAN_GREEN;
                timer_pedestrian = 0;
            } else {
                timer_pedestrian++;
            }
        } else if(pedestrian_state == PEDESTRIAN_GREEN) {
            if(timer_pedestrian >= 20) {
                pedestrian_state = PEDESTRIAN_RED;
                timer_pedestrian = 0;
            } else {
                timer_pedestrian++;
            }
        }

        sleep(1);
    }

    return 0;
}