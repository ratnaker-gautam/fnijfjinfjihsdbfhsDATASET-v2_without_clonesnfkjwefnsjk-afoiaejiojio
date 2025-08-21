//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

int main() {
    int current_light = RED_LIGHT;
    int light_change_countdown = LIGHT_CHANGE_INTERVAL;

    while (1) {
        printf("Current light: ");
        switch (current_light) {
            case RED_LIGHT:
                printf("red\n");
                break;
            case YELLOW_LIGHT:
                printf("yellow\n");
                break;
            case GREEN_LIGHT:
                printf("green\n");
                break;
            default:
                printf("unknown\n");
        }

        if (light_change_countdown <= 0) {
            light_change_countdown = LIGHT_CHANGE_INTERVAL;

            switch (current_light) {
                case RED_LIGHT:
                    current_light = GREEN_LIGHT;
                    break;
                case YELLOW_LIGHT:
                    current_light = RED_LIGHT;
                    break;
                case GREEN_LIGHT:
                    current_light = YELLOW_LIGHT;
                    break;
            }
        } else {
            light_change_countdown--;
        }

        sleep(1);
    }

    return 0;
}