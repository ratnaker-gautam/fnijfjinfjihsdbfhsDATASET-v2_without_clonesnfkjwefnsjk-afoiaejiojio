//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_DELAY 5 // seconds

int main() {
    int current_light = RED_LIGHT;
    int next_light = GREEN_LIGHT;
    int light_change_time = LIGHT_CHANGE_DELAY;

    printf("Traffic Light Controller initialized\n");

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Current light: RED\n");
                break;
            case YELLOW_LIGHT:
                printf("Current light: YELLOW\n");
                break;
            case GREEN_LIGHT:
                printf("Current light: GREEN\n");
                break;
            default:
                printf("Invalid light\n");
                exit(1);
        }

        if (light_change_time == 0) {
            printf("Changing light from %d to %d\n", current_light, next_light);

            switch (next_light) {
                case RED_LIGHT:
                    printf("Next light: RED\n");
                    break;
                case YELLOW_LIGHT:
                    printf("Next light: YELLOW\n");
                    break;
                case GREEN_LIGHT:
                    printf("Next light: GREEN\n");
                    break;
                default:
                    printf("Invalid light\n");
                    exit(1);
            }

            current_light = next_light;
            next_light = (next_light + 1) % 3;

            light_change_time = LIGHT_CHANGE_DELAY;
        } else {
            light_change_time--;
        }

        sleep(1);
    }

    return 0;
}