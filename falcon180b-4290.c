//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 1
#define YELLOW 2
#define RED 3
#define PEDESTRIAN 4
#define EMERGENCY 5

#define SECONDS_GREEN 10
#define SECONDS_YELLOW 3
#define SECONDS_RED 20
#define SECONDS_PEDESTRIAN 15
#define SECONDS_EMERGENCY 30

int main() {
    int state = GREEN;
    int counter = 0;
    int pedestrians = 0;
    int emergency = 0;

    while(1) {
        printf("Current state: ");
        switch(state) {
            case GREEN:
                printf("Green\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case RED:
                printf("Red\n");
                break;
            case PEDESTRIAN:
                printf("Pedestrian\n");
                break;
            case EMERGENCY:
                printf("Emergency\n");
                break;
        }

        if(state == GREEN) {
            counter = 0;
            pedestrians = 0;
            emergency = 0;
        }

        if(counter == SECONDS_GREEN) {
            state = YELLOW;
            counter = 0;
        }

        if(counter == SECONDS_YELLOW) {
            state = RED;
            counter = 0;
        }

        if(counter == SECONDS_RED) {
            state = GREEN;
            counter = 0;
        }

        if(state == PEDESTRIAN) {
            counter = 0;
        }

        if(counter == SECONDS_PEDESTRIAN) {
            state = GREEN;
            counter = 0;
            pedestrians = 0;
        }

        if(state == EMERGENCY) {
            counter = 0;
        }

        if(counter == SECONDS_EMERGENCY) {
            state = GREEN;
            counter = 0;
            emergency = 0;
        }

        if(pedestrians == 1) {
            state = PEDESTRIAN;
            counter = 0;
        }

        if(emergency == 1) {
            state = EMERGENCY;
            counter = 0;
        }

        counter++;
        sleep(1);
    }

    return 0;
}