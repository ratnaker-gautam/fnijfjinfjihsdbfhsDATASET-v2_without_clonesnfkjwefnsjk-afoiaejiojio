//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20

void traffic_light_controller(int num_of_lights) {
    int current_light = 0;
    int light_duration = 0;

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("RED LIGHT ON\n");
                light_duration = RED_LIGHT_DURATION;
                break;
            case YELLOW_LIGHT:
                printf("YELLOW LIGHT ON\n");
                light_duration = YELLOW_LIGHT_DURATION;
                break;
            case GREEN_LIGHT:
                printf("GREEN LIGHT ON\n");
                light_duration = GREEN_LIGHT_DURATION;
                break;
            default:
                printf("NO LIGHT ON\n");
                light_duration = 0;
                break;
        }

        if (light_duration > 0) {
            printf("LIGHT DURATION: %d seconds\n", light_duration);
            light_duration--;
        } else {
            printf("LIGHT TURNED OFF\n");
            current_light = (current_light + 1) % num_of_lights;
            light_duration = 0;
        }

        sleep(1);
    }
}

int main(int argc, char *argv[]) {
    int num_of_lights = 3;

    printf("TRAFFIC LIGHT CONTROLLER\n");
    printf("NUMBER OF LIGHTS: %d\n", num_of_lights);

    traffic_light_controller(num_of_lights);

    return 0;
}