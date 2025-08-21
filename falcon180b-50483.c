//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

void init_lights() {
    printf("Initializing traffic lights...\n");
    printf("Traffic light 1: ");
    switch(rand() % 3) {
        case 0:
            printf("Red\n");
            break;
        case 1:
            printf("Yellow\n");
            break;
        case 2:
            printf("Green\n");
            break;
    }
    printf("Traffic light 2: ");
    switch(rand() % 3) {
        case 0:
            printf("Red\n");
            break;
        case 1:
            printf("Yellow\n");
            break;
        case 2:
            printf("Green\n");
            break;
    }
    printf("Pedestrian light: ");
    switch(rand() % 2) {
        case 0:
            printf("Red\n");
            break;
        case 1:
            printf("Green\n");
            break;
    }
}

void change_lights() {
    int light1 = rand() % 3;
    int light2 = rand() % 3;
    int pedestrian_light = rand() % 2;

    printf("Changing traffic lights...\n");
    printf("Traffic light 1: ");
    switch(light1) {
        case RED_LIGHT:
            printf("Red\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow\n");
            break;
        case GREEN_LIGHT:
            printf("Green\n");
            break;
    }
    printf("Traffic light 2: ");
    switch(light2) {
        case RED_LIGHT:
            printf("Red\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow\n");
            break;
        case GREEN_LIGHT:
            printf("Green\n");
            break;
    }
    printf("Pedestrian light: ");
    switch(pedestrian_light) {
        case RED_LIGHT:
            printf("Red\n");
            break;
        case GREEN_LIGHT:
            printf("Green\n");
            break;
    }
}

int main() {
    srand(time(NULL));

    init_lights();

    int count = 0;
    while(count < 10) {
        change_lights();
        count++;
        sleep(1);
    }

    return 0;
}