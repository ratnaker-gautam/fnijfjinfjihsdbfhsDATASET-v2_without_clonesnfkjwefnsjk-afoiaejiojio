//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5

int main() {
    int current_light = GREEN;
    int pedestrian_light = PEDESTRIAN_RED;
    int timer = 0;

    while(1) {
        printf("Current light: ");
        switch(current_light) {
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
                printf("Invalid light\n");
        }

        printf("Pedestrian light: ");
        switch(pedestrian_light) {
            case PEDESTRIAN_RED:
                printf("Red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Green\n");
                break;
            default:
                printf("Invalid light\n");
        }

        if(current_light == RED) {
            printf("All vehicles must stop!\n");
        } else if(current_light == YELLOW) {
            printf("Prepare to stop or go through if safe to do so!\n");
        } else if(current_light == GREEN) {
            printf("All vehicles may proceed!\n");
        } else {
            printf("Invalid light\n");
        }

        if(pedestrian_light == PEDESTRIAN_RED) {
            printf("Pedestrians must not cross!\n");
        } else if(pedestrian_light == PEDESTRIAN_GREEN) {
            printf("Pedestrians may cross!\n");
        } else {
            printf("Invalid light\n");
        }

        if(timer == 0) {
            srand(time(NULL));
            int random_time = rand() % 10 + 1;
            timer = random_time;
            printf("Light will change in %d seconds...\n", random_time);
        } else {
            timer--;
            printf("Light will change in %d seconds...\n", timer);
        }

        if(timer == 0) {
            if(current_light == GREEN) {
                current_light = YELLOW;
                pedestrian_light = RED;
            } else if(current_light == YELLOW) {
                current_light = RED;
                pedestrian_light = GREEN;
            } else if(current_light == RED) {
                current_light = GREEN;
                pedestrian_light = PEDESTRIAN_RED;
            } else {
                current_light = GREEN;
                pedestrian_light = PEDESTRIAN_GREEN;
            }

            timer = rand() % 10 + 1;
            printf("\n");
        }

        sleep(1);
    }

    return 0;
}