//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

int main() {
    int current_light = RED_LIGHT;
    int timer = 0;
    int pedestrian_button_pressed = 0;
    int emergency_vehicle_detected = 0;

    while (1) {
        if (current_light == RED_LIGHT) {
            printf("Traffic Light: Red\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("Traffic Light: Yellow\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("Traffic Light: Green\n");
        }

        if (timer >= 5) {
            if (current_light == RED_LIGHT) {
                current_light = GREEN_LIGHT;
                timer = 0;
            } else if (current_light == GREEN_LIGHT) {
                current_light = YELLOW_LIGHT;
                timer = 0;
            } else if (current_light == YELLOW_LIGHT) {
                current_light = RED_LIGHT;
                timer = 0;
            }
        }

        if (pedestrian_button_pressed) {
            if (current_light == RED_LIGHT) {
                current_light = GREEN_LIGHT;
                timer = 0;
            }
        }

        if (emergency_vehicle_detected) {
            if (current_light == RED_LIGHT) {
                current_light = GREEN_LIGHT;
                timer = 0;
            }
        }

        timer++;
        sleep(1);
    }

    return 0;
}