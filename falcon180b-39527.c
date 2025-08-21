//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

int main() {
    int current_light = RED_LIGHT;
    int previous_light = RED_LIGHT;
    int countdown_timer = 0;

    while (1) {
        printf("Current traffic light: ");
        switch (current_light) {
            case RED_LIGHT:
                printf("RED\n");
                break;
            case YELLOW_LIGHT:
                printf("YELLOW\n");
                break;
            case GREEN_LIGHT:
                printf("GREEN\n");
                break;
            default:
                printf("Invalid\n");
        }

        if (countdown_timer > 0) {
            countdown_timer--;
        } else {
            countdown_timer = 0;
            previous_light = current_light;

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
        }

        printf("Previous traffic light: ");
        switch (previous_light) {
            case RED_LIGHT:
                printf("RED\n");
                break;
            case YELLOW_LIGHT:
                printf("YELLOW\n");
                break;
            case GREEN_LIGHT:
                printf("GREEN\n");
                break;
            default:
                printf("Invalid\n");
        }

        if (current_light == RED_LIGHT) {
            countdown_timer = RED_LIGHT_DURATION;
        } else if (current_light == YELLOW_LIGHT) {
            countdown_timer = YELLOW_LIGHT_DURATION;
        } else if (current_light == GREEN_LIGHT) {
            countdown_timer = GREEN_LIGHT_DURATION;
        }

        sleep(1);
    }

    return 0;
}