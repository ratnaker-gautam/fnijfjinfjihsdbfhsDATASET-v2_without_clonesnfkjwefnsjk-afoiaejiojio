//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

#define LIGHT_INTERVAL 5 // in seconds
#define PEDESTRIAN_INTERVAL 10 // in seconds

int main() {
    int light = RED;
    int pedestrian_light = PEDESTRIAN_RED;
    int current_time = 0;
    int last_time = 0;

    srand(time(NULL));

    while (1) {
        // Check if it's time to change the light
        if (current_time - last_time >= LIGHT_INTERVAL) {
            last_time = current_time;

            switch (light) {
                case RED:
                    light = GREEN;
                    break;
                case YELLOW:
                    light = RED;
                    break;
                case GREEN:
                    light = YELLOW;
                    break;
            }
        }

        // Check if it's time to change the pedestrian light
        if (current_time - last_time >= PEDESTRIAN_INTERVAL) {
            last_time = current_time;

            switch (pedestrian_light) {
                case PEDESTRIAN_RED:
                    pedestrian_light = PEDESTRIAN_GREEN;
                    break;
                case PEDESTRIAN_GREEN:
                    pedestrian_light = PEDESTRIAN_RED;
                    break;
            }
        }

        // Print the current state of the lights
        printf("Current light: ");
        switch (light) {
            case RED:
                printf("red\n");
                break;
            case YELLOW:
                printf("yellow\n");
                break;
            case GREEN:
                printf("green\n");
                break;
        }

        printf("Current pedestrian light: ");
        switch (pedestrian_light) {
            case PEDESTRIAN_RED:
                printf("red\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("green\n");
                break;
        }

        // Wait for a random amount of time between 0 and 1 second
        current_time += rand() % 1000;
        usleep(current_time * 1000);
    }

    return 0;
}