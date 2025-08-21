//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

int main() {
    int currentLight = RED;
    int pedestrianLight = PEDESTRIAN_RED;
    int lightDuration = 10; // in seconds
    int pedestrianDuration = 30; // in seconds

    while(1) {
        switch(currentLight) {
            case RED:
                printf("Light is red\n");
                break;
            case YELLOW:
                printf("Light is yellow\n");
                break;
            case GREEN:
                printf("Light is green\n");
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrian light is red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian light is green\n");
                break;
            default:
                printf("Invalid light\n");
        }

        if(currentLight == RED) {
            printf("Waiting for timer to change light...\n");
            sleep(lightDuration);
            currentLight = GREEN;
            pedestrianLight = PEDESTRIAN_RED;
        }
        else if(currentLight == GREEN) {
            printf("Waiting for timer to change light...\n");
            sleep(lightDuration);
            currentLight = YELLOW;
            pedestrianLight = PEDESTRIAN_GREEN;
        }
        else if(currentLight == YELLOW) {
            printf("Waiting for timer to change light...\n");
            sleep(lightDuration);
            currentLight = RED;
            pedestrianLight = PEDESTRIAN_RED;
        }
        else if(currentLight == PEDESTRIAN_RED) {
            printf("Waiting for timer to change light...\n");
            sleep(pedestrianDuration);
            currentLight = GREEN;
            pedestrianLight = PEDESTRIAN_GREEN;
        }
        else if(currentLight == PEDESTRIAN_GREEN) {
            printf("Waiting for timer to change light...\n");
            sleep(pedestrianDuration);
            currentLight = RED;
            pedestrianLight = PEDESTRIAN_RED;
        }
    }

    return 0;
}