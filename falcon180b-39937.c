//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_pressed = 0;
    int random_light_change = 0;
    int random_pedestrian_press = 0;
    int light_change_interval = 5; // in seconds
    int pedestrian_press_interval = 10; // in seconds

    srand(time(NULL));

    while (1) {
        if (current_light == RED_LIGHT) {
            if (random_light_change == 1) {
                current_light = GREEN_LIGHT;
                printf("Traffic light changed to green\n");
            }
        } else if (current_light == GREEN_LIGHT) {
            if (random_light_change == 1) {
                current_light = YELLOW_LIGHT;
                printf("Traffic light changed to yellow\n");
            } else if (random_pedestrian_press == 1) {
                current_light = PEDESTRIAN_LIGHT;
                printf("Traffic light changed to pedestrian\n");
            }
        } else if (current_light == YELLOW_LIGHT) {
            if (random_light_change == 1) {
                current_light = RED_LIGHT;
                printf("Traffic light changed to red\n");
            }
        } else if (current_light == PEDESTRIAN_LIGHT) {
            if (random_pedestrian_press == 1) {
                current_light = GREEN_LIGHT;
                printf("Traffic light changed to green\n");
            }
        }

        if (current_light!= PEDESTRIAN_LIGHT) {
            if (pedestrian_pressed == 1) {
                pedestrian_pressed = 0;
                current_light = PEDESTRIAN_LIGHT;
                printf("Traffic light changed to pedestrian\n");
            }
        }

        if (current_light == PEDESTRIAN_LIGHT && pedestrian_pressed == 0) {
            random_pedestrian_press = rand() % 2;
            if (random_pedestrian_press == 1) {
                printf("Pedestrian pressed the button\n");
                pedestrian_pressed = 1;
            }
        }

        if (current_light!= PEDESTRIAN_LIGHT && pedestrian_pressed == 0) {
            random_light_change = rand() % 2;
            if (random_light_change == 1) {
                printf("Light changed automatically\n");
            }
        }

        sleep(light_change_interval);
    }

    return 0;
}