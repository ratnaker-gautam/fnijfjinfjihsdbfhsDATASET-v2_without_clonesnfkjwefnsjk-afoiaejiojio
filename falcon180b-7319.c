//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20
#define PEDESTRIAN_TIME 30

void traffic_light_controller(int *current_light, int *time_left) {
    switch (*current_light) {
        case RED_LIGHT:
            *time_left = RED_TIME;
            printf("Current light is RED\n");
            break;
        case YELLOW_LIGHT:
            *time_left = YELLOW_TIME;
            printf("Current light is YELLOW\n");
            break;
        case GREEN_LIGHT:
            *time_left = GREEN_TIME;
            printf("Current light is GREEN\n");
            break;
        case PEDESTRIAN_LIGHT:
            *time_left = PEDESTRIAN_TIME;
            printf("Current light is PEDESTRIAN\n");
            break;
        default:
            printf("Invalid light\n");
            exit(1);
    }
}

void change_light(int *current_light) {
    switch (*current_light) {
        case RED_LIGHT:
            *current_light = GREEN_LIGHT;
            break;
        case YELLOW_LIGHT:
            *current_light = RED_LIGHT;
            break;
        case GREEN_LIGHT:
            *current_light = YELLOW_LIGHT;
            break;
        case PEDESTRIAN_LIGHT:
            *current_light = RED_LIGHT;
            break;
        default:
            printf("Invalid light\n");
            exit(1);
    }
}

void pedestrian_button_pressed() {
    int current_light = RED_LIGHT;
    int time_left = RED_TIME;

    while (time_left > 0) {
        traffic_light_controller(&current_light, &time_left);
        printf("Time left for %d: %d\n", current_light, time_left);
        sleep(1);
    }

    change_light(&current_light);
}

int main() {
    srand(time(NULL));

    int current_light = RED_LIGHT;
    int time_left = RED_TIME;

    while (1) {
        traffic_light_controller(&current_light, &time_left);
        printf("Current light is %d with %d seconds left\n", current_light, time_left);
        sleep(1);

        if (time_left == 0) {
            change_light(&current_light);
        }
    }

    return 0;
}