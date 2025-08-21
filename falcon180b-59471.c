//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define RED_PEDESTRIAN_LIGHT 5
#define GREEN_PEDESTRIAN_LIGHT 6

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = RED_PEDESTRIAN_LIGHT;
    int light_change_counter = 0;
    bool pedestrian_pressed = false;

    printf("Traffic Light Controller\n");

    while (true) {
        system("clear");

        printf("Current light: ");
        if (current_light == RED_LIGHT) {
            printf("red\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("yellow\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("green\n");
        }

        printf("Pedestrian light: ");
        if (pedestrian_light == RED_PEDESTRIAN_LIGHT) {
            printf("red\n");
        } else if (pedestrian_light == GREEN_PEDESTRIAN_LIGHT) {
            printf("green\n");
        }

        if (light_change_counter == LIGHT_CHANGE_INTERVAL) {
            light_change_counter = 0;

            if (current_light == RED_LIGHT) {
                current_light = GREEN_LIGHT;
                pedestrian_light = RED_PEDESTRIAN_LIGHT;
            } else if (current_light == GREEN_LIGHT) {
                current_light = YELLOW_LIGHT;
                pedestrian_light = GREEN_PEDESTRIAN_LIGHT;
            } else if (current_light == YELLOW_LIGHT) {
                current_light = RED_LIGHT;
                pedestrian_light = RED_PEDESTRIAN_LIGHT;
            }

            printf("\nLight changed.\n");
        }

        if (current_light == RED_LIGHT && pedestrian_pressed) {
            current_light = GREEN_LIGHT;
            pedestrian_light = RED_PEDESTRIAN_LIGHT;
            printf("\nLight changed due to pedestrian request.\n");
        }

        light_change_counter++;
        sleep(1);
    }

    return 0;
}