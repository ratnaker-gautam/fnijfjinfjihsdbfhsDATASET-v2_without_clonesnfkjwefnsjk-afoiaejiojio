//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DELAY 10
#define YELLOW_LIGHT_DELAY 5
#define GREEN_LIGHT_DELAY 15

int main() {
    int light_state = RED_LIGHT;
    int light_delay = RED_LIGHT_DELAY;

    while (1) {
        printf("Current light state: %d\n", light_state);
        printf("Current light delay: %d\n", light_delay);

        switch (light_state) {
            case RED_LIGHT:
                printf("Red light is on.\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                break;
            default:
                printf("Invalid light state.\n");
                break;
        }

        switch (light_state) {
            case RED_LIGHT:
                light_state = GREEN_LIGHT;
                light_delay = GREEN_LIGHT_DELAY;
                break;
            case YELLOW_LIGHT:
                light_state = RED_LIGHT;
                light_delay = RED_LIGHT_DELAY;
                break;
            case GREEN_LIGHT:
                light_state = YELLOW_LIGHT;
                light_delay = YELLOW_LIGHT_DELAY;
                break;
            default:
                break;
        }

        sleep(light_delay);
    }

    return 0;
}