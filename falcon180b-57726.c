//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

// Function Prototypes
void init_lights(void);
void change_light(int);

int main(void) {
    init_lights();

    while (1) {
        change_light(RED_LIGHT);
        sleep(5);
        change_light(GREEN_LIGHT);
        sleep(10);
        change_light(YELLOW_LIGHT);
        sleep(3);
        change_light(RED_LIGHT);
        sleep(5);
    }

    return 0;
}

// Initialize the lights
void init_lights(void) {
    printf("Initializing lights...\n");
    printf("Light 1: Red\n");
    printf("Light 2: Yellow\n");
    printf("Light 3: Green\n");
}

// Change the current light
void change_light(int light) {
    switch (light) {
        case RED_LIGHT:
            printf("Light is now red.\n");
            break;
        case YELLOW_LIGHT:
            printf("Light is now yellow.\n");
            break;
        case GREEN_LIGHT:
            printf("Light is now green.\n");
            break;
        default:
            printf("Invalid light.\n");
            break;
    }
}