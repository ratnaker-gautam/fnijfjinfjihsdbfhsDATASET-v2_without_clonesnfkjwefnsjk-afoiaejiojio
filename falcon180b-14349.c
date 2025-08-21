//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

void traffic_light_controller() {
    int current_light = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light is on\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on\n");
                break;
            default:
                printf("Invalid light\n");
        }

        sleep(duration);
        duration = (current_light == RED_LIGHT? GREEN_LIGHT_DURATION : YELLOW_LIGHT_DURATION);
        current_light = (current_light == GREEN_LIGHT? RED_LIGHT : current_light + 1);
    }
}

int main() {
    srand(time(NULL));

    int num_lights = rand() % 10 + 1;
    for (int i = 0; i < num_lights; i++) {
        int duration = rand() % 10 + 1;
        printf("Light %d is on for %d seconds\n", i + 1, duration);
        sleep(duration);
        printf("Light %d is off\n", i + 1);
    }

    traffic_light_controller();

    return 0;
}