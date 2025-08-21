//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

int main() {
    int light_state = RED_LIGHT;
    int pedestrian_light_state = PEDESTRIAN_LIGHT;
    int timer = 0;
    int timer_max = 10; // seconds

    while (1) {
        printf("Current traffic light state: %d\n", light_state);
        printf("Current pedestrian light state: %d\n", pedestrian_light_state);
        printf("Timer: %d\n", timer);

        if (light_state == RED_LIGHT) {
            if (timer >= timer_max) {
                light_state = GREEN_LIGHT;
                pedestrian_light_state = PEDESTRIAN_LIGHT;
                timer = 0;
            } else {
                timer++;
            }
        } else if (light_state == GREEN_LIGHT) {
            if (timer >= timer_max) {
                light_state = YELLOW_LIGHT;
                pedestrian_light_state = PEDESTRIAN_LIGHT;
                timer = 0;
            } else {
                timer++;
            }
        } else if (light_state == YELLOW_LIGHT) {
            if (timer >= timer_max) {
                light_state = RED_LIGHT;
                pedestrian_light_state = PEDESTRIAN_LIGHT;
                timer = 0;
            } else {
                timer++;
            }
        }

        if (pedestrian_light_state == PEDESTRIAN_LIGHT) {
            if (timer >= timer_max) {
                pedestrian_light_state = RED_LIGHT;
                timer = 0;
            } else {
                timer++;
            }
        }

        if (light_state == RED_LIGHT && pedestrian_light_state == RED_LIGHT) {
            printf("All lights are red. Traffic is stopped.\n");
        } else if (light_state == GREEN_LIGHT && pedestrian_light_state == RED_LIGHT) {
            printf("Green light for traffic. Pedestrians must wait.\n");
        } else if (light_state == YELLOW_LIGHT && pedestrian_light_state == RED_LIGHT) {
            printf("Yellow light for traffic. Pedestrians must wait.\n");
        } else if (light_state == RED_LIGHT && pedestrian_light_state == GREEN_LIGHT) {
            printf("Red light for traffic. Green light for pedestrians.\n");
        }

        sleep(1);
    }

    return 0;
}