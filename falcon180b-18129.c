//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define MAX_LIGHTS 4
#define LIGHT_CHANGE_INTERVAL 5

int main() {
    int light_state[MAX_LIGHTS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
    int current_light = 0;

    srand(time(NULL));

    while (1) {
        printf("Current light: %d\n", current_light);
        switch (light_state[current_light]) {
            case RED_LIGHT:
                printf("The light is red.\n");
                break;
            case YELLOW_LIGHT:
                printf("The light is yellow.\n");
                break;
            case GREEN_LIGHT:
                printf("The light is green.\n");
                break;
            default:
                printf("Invalid light state.\n");
        }

        if (light_state[current_light] == GREEN_LIGHT) {
            light_state[current_light] = YELLOW_LIGHT;
        } else if (light_state[current_light] == YELLOW_LIGHT) {
            light_state[current_light] = RED_LIGHT;
        }

        if (current_light == MAX_LIGHTS - 1) {
            current_light = 0;
        } else {
            current_light++;
        }

        sleep(LIGHT_CHANGE_INTERVAL);
    }

    return 0;
}