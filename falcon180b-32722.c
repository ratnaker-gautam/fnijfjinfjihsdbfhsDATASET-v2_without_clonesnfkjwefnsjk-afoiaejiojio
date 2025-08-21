//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_GREEN 3
#define PEDESTRIAN_RED 4

#define LIGHT_DELAY 3 // in seconds
#define PEDESTRIAN_DELAY 10 // in seconds

void light_change(int* light_state, int direction) {
    switch(*light_state) {
        case RED:
            *light_state = GREEN;
            break;
        case GREEN:
            *light_state = YELLOW;
            break;
        case YELLOW:
            *light_state = RED;
            break;
        case PEDESTRIAN_GREEN:
            *light_state = PEDESTRIAN_RED;
            break;
        case PEDESTRIAN_RED:
            *light_state = PEDESTRIAN_GREEN;
            break;
    }
}

int main() {
    int light_state = RED;
    int pedestrian_state = PEDESTRIAN_RED;

    while(1) {
        light_change(&light_state, 1);
        printf("Light state: ");
        switch(light_state) {
            case RED:
                printf("Red\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian Green\n");
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrian Red\n");
                break;
        }
        sleep(LIGHT_DELAY);

        light_change(&light_state, -1);
        printf("Light state: ");
        switch(light_state) {
            case RED:
                printf("Red\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian Green\n");
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrian Red\n");
                break;
        }
        sleep(LIGHT_DELAY);

        light_change(&pedestrian_state, 1);
        printf("Pedestrian state: ");
        switch(pedestrian_state) {
            case PEDESTRIAN_RED:
                printf("Red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Green\n");
                break;
        }
        sleep(PEDESTRIAN_DELAY);

        light_change(&pedestrian_state, -1);
        printf("Pedestrian state: ");
        switch(pedestrian_state) {
            case PEDESTRIAN_RED:
                printf("Red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Green\n");
                break;
        }
        sleep(PEDESTRIAN_DELAY);
    }

    return 0;
}