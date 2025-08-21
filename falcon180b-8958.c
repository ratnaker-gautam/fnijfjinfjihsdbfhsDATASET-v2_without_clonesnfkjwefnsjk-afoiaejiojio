//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int red_light_duration = 30;
    int yellow_light_duration = 10;
    int green_light_duration = 30;
    int total_cycle_duration = red_light_duration + yellow_light_duration + green_light_duration;
    int current_light_duration = 0;
    int current_light = 1; // 1 = green, 2 = yellow, 3 = red
    int pedestrian_button_pressed = 0;

    printf("Starting traffic light controller...\n");

    while (1) {
        if (pedestrian_button_pressed) {
            printf("Pedestrian button pressed, stopping traffic.\n");
            current_light = 3;
            current_light_duration = red_light_duration;
            pedestrian_button_pressed = 0;
        }

        switch (current_light) {
            case 1:
                printf("Green light on.\n");
                break;
            case 2:
                printf("Yellow light on.\n");
                break;
            case 3:
                printf("Red light on.\n");
                break;
        }

        if (current_light_duration == 0) {
            switch (current_light) {
                case 1:
                    current_light = 2;
                    current_light_duration = yellow_light_duration;
                    break;
                case 2:
                    current_light = 3;
                    current_light_duration = red_light_duration;
                    break;
                case 3:
                    current_light = 1;
                    current_light_duration = green_light_duration;
                    break;
            }
        }

        current_light_duration--;

        if (current_light_duration == 0) {
            if (current_light == 3) {
                printf("Stopping traffic.\n");
            } else {
                printf("Starting traffic.\n");
            }
        }

        sleep(1);
    }

    return 0;
}