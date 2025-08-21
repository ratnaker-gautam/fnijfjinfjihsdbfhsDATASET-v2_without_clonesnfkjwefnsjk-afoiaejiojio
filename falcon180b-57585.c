//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define GREEN 1
#define YELLOW 2

#define NORTH_SOUTH 0
#define EAST_WEST 1
#define PEDESTRIAN 2

int main() {
    int state = RED;
    int direction = NORTH_SOUTH;
    int pedestrian_state = RED;
    int count = 0;

    while(1) {
        system("clear");
        printf("Current state: ");
        if(state == RED) {
            printf("Red light\n");
        } else if(state == GREEN) {
            printf("Green light\n");
        } else {
            printf("Yellow light\n");
        }

        printf("Current direction: ");
        if(direction == NORTH_SOUTH) {
            printf("North-South\n");
        } else if(direction == EAST_WEST) {
            printf("East-West\n");
        } else {
            printf("Pedestrian crossing\n");
        }

        printf("Current pedestrian state: ");
        if(pedestrian_state == RED) {
            printf("Do not cross\n");
        } else {
            printf("Cross\n");
        }

        if(count == 10) {
            state = (state + 1) % 3;
            count = 0;
        }
        count++;

        if(state == GREEN && direction == NORTH_SOUTH) {
            system("afplay green_light.mp3 &");
        } else if(state == GREEN && direction == EAST_WEST) {
            system("afplay green_light.mp3 &");
        } else if(state == YELLOW && direction == NORTH_SOUTH) {
            system("afplay yellow_light.mp3 &");
        } else if(state == YELLOW && direction == EAST_WEST) {
            system("afplay yellow_light.mp3 &");
        } else if(state == RED && direction == NORTH_SOUTH) {
            system("afplay red_light.mp3 &");
        } else if(state == RED && direction == EAST_WEST) {
            system("afplay red_light.mp3 &");
        } else if(pedestrian_state == RED) {
            system("afplay do_not_cross.mp3 &");
        } else {
            system("afplay cross.mp3 &");
        }

        sleep(1);
    }

    return 0;
}