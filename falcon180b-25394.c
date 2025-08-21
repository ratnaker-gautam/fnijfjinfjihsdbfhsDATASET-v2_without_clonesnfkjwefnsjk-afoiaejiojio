//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4

int main() {
    int current_light = RED_LIGHT;
    int timer = 0;
    bool pedestrian_button_pressed = false;

    while (true) {
        printf("Current light: %d\n", current_light);

        if (current_light == RED_LIGHT) {
            printf("Stop! Red light!\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("Slow down! Yellow light!\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("Go! Green light!\n");
        } else if (current_light == PEDESTRIAN_LIGHT) {
            printf("Wait for pedestrians!\n");
        }

        if (timer == 0) {
            srand(time(NULL));
            current_light = rand() % NUM_LIGHTS;
            timer = rand() % 10 + 1;
        } else {
            timer--;
        }

        if (current_light == PEDESTRIAN_LIGHT && timer == 0) {
            printf("Pedestrian button pressed!\n");
            pedestrian_button_pressed = true;
        }

        if (pedestrian_button_pressed) {
            current_light = PEDESTRIAN_LIGHT;
            timer = rand() % 10 + 1;
        }

        if (timer == 0) {
            pedestrian_button_pressed = false;
        }

        sleep(1);
    }

    return 0;
}