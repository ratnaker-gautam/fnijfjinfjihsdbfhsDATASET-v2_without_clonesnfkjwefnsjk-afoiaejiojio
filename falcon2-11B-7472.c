//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int red_light = 1; // Red light is on
    int yellow_light = 0; // Yellow light is off
    int green_light = 0; // Green light is off

    srand(time(NULL)); // Seed random number generator

    while (1) {
        // Randomly choose a light to turn on
        if (rand() % 3 == 0) {
            if (red_light) {
                printf("Red light is on\n");
                red_light = 0;
            } else if (yellow_light) {
                printf("Yellow light is on\n");
                yellow_light = 0;
            } else {
                printf("Green light is on\n");
                green_light = 1;
            }
        } else if (rand() % 3 == 1) {
            if (green_light) {
                printf("Green light is on\n");
                green_light = 0;
            } else if (yellow_light) {
                printf("Yellow light is on\n");
                yellow_light = 0;
            } else {
                printf("Red light is on\n");
                red_light = 1;
            }
        } else {
            if (green_light) {
                printf("Green light is on\n");
                green_light = 0;
            } else if (yellow_light) {
                printf("Yellow light is on\n");
                yellow_light = 0;
            } else {
                printf("Red light is on\n");
                red_light = 1;
            }
        }

        // Wait for a random amount of time
        sleep(rand() % 5);
    }

    return 0;
}