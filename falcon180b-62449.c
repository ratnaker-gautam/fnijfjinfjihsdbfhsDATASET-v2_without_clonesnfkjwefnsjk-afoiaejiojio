//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_CHANGE_DELAY 10 // seconds

void traffic_light_controller(int light_state) {
    switch (light_state) {
        case RED_LIGHT:
            printf("Traffic light is red.\n");
            break;
        case YELLOW_LIGHT:
            printf("Traffic light is yellow.\n");
            break;
        case GREEN_LIGHT:
            printf("Traffic light is green.\n");
            break;
    }
}

int main() {
    int light_state = RED_LIGHT;
    int light_change_time = LIGHT_CHANGE_DELAY;

    while (1) {
        printf("Current traffic light state: ");
        traffic_light_controller(light_state);
        printf("Next light change in %d seconds.\n", light_change_time);

        switch (light_state) {
            case RED_LIGHT:
                light_state = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                light_state = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                light_state = RED_LIGHT;
                break;
        }

        light_change_time = rand() % (LIGHT_CHANGE_DELAY * 2) + 1; // randomize the next light change time between 1 and 20 seconds
        sleep(light_change_time);
    }

    return 0;
}