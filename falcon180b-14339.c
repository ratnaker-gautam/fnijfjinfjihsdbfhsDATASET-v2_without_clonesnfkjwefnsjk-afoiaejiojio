//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7
#define PEDESTRIAN_LIGHT_DURATION 10

int main() {
    int light_state = RED_LIGHT;
    int pedestrian_light_state = PEDESTRIAN_LIGHT;
    int timer = 0;
    int pedestrian_timer = 0;
    int light_duration = RED_LIGHT_DURATION;
    int pedestrian_light_duration = PEDESTRIAN_LIGHT_DURATION;

    while (1) {
        printf("Current light state: ");
        if (light_state == RED_LIGHT) {
            printf("Red\n");
        } else if (light_state == YELLOW_LIGHT) {
            printf("Yellow\n");
        } else if (light_state == GREEN_LIGHT) {
            printf("Green\n");
        } else {
            printf("Error\n");
        }

        printf("Current pedestrian light state: ");
        if (pedestrian_light_state == PEDESTRIAN_LIGHT) {
            printf("On\n");
        } else {
            printf("Off\n");
        }

        if (timer >= light_duration) {
            timer = 0;
            if (light_state == RED_LIGHT) {
                light_state = GREEN_LIGHT;
            } else if (light_state == GREEN_LIGHT) {
                light_state = YELLOW_LIGHT;
            } else if (light_state == YELLOW_LIGHT) {
                light_state = RED_LIGHT;
            }
        } else {
            timer++;
        }

        if (pedestrian_timer >= pedestrian_light_duration) {
            pedestrian_timer = 0;
            if (pedestrian_light_state == PEDESTRIAN_LIGHT) {
                pedestrian_light_state =!PEDESTRIAN_LIGHT;
            } else {
                pedestrian_light_state = PEDESTRIAN_LIGHT;
            }
        } else {
            pedestrian_timer++;
        }

        printf("Light duration: %d seconds\n", light_duration);
        printf("Pedestrian light duration: %d seconds\n", pedestrian_light_duration);

        if (light_state == GREEN_LIGHT && pedestrian_light_state == PEDESTRIAN_LIGHT) {
            printf("Warning: Pedestrians crossing!\n");
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}