//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize variables
    int current_light = RED_LIGHT;
    int timer = 0;

    // Loop until user wants to exit
    while (1) {
        // Print current light
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light\n");
                break;
            case GREEN_LIGHT:
                printf("Green light\n");
                break;
        }

        // Update timer
        timer++;

        // Change light if timer reaches limit
        if (timer == RED_LIGHT_DURATION) {
            current_light = YELLOW_LIGHT;
            timer = 0;
        } else if (timer == YELLOW_LIGHT_DURATION) {
            current_light = GREEN_LIGHT;
            timer = 0;
        } else if (timer == GREEN_LIGHT_DURATION) {
            current_light = RED_LIGHT;
            timer = 0;
        }

        // Wait for random time between 0 and 1 second
        int wait_time = rand() % 1000;
        usleep(wait_time * 1000);
    }

    return 0;
}