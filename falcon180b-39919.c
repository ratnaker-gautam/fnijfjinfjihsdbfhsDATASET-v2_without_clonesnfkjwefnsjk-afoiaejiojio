//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 5

int current_light = RED_LIGHT;
int next_light = GREEN_LIGHT;
int pedestrian_light = PEDESTRIAN_LIGHT;

void change_light(int current, int next) {
    current_light = next;
    next_light = (next + 1) % NUM_LIGHTS;
}

void pedestrian_crossing() {
    printf("Pedestrian crossing...\n");
    current_light = PEDESTRIAN_LIGHT;
    next_light = RED_LIGHT;
    sleep(1);
    printf("Pedestrian crossing complete.\n");
    current_light = next_light;
}

void emergency_vehicle() {
    printf("Emergency vehicle approaching...\n");
    current_light = RED_LIGHT;
    next_light = GREEN_LIGHT;
    sleep(2);
    printf("Emergency vehicle passed.\n");
    current_light = next_light;
}

int main() {
    srand(time(NULL));

    printf("Traffic light controller starting up...\n");

    while (1) {
        change_light(current_light, next_light);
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
            case PEDESTRIAN_LIGHT:
                printf("pedestrian\n");
                break;
            default:
                printf("unknown\n");
                break;
        }
        sleep(1);
    }

    return 0;
}