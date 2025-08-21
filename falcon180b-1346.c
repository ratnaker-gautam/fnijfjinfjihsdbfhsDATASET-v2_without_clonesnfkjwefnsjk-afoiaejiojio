//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4

#define RED_LIGHT_DURATION 60
#define GREEN_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5
#define PEDESTRIAN_LIGHT_DURATION 20

void traffic_light_controller(int* current_light) {
    srand(time(NULL));

    int next_light = rand() % 4;

    switch (*current_light) {
        case RED:
            printf("Current light: Red\n");
            if (next_light == RED) {
                printf("Next light: Red\n");
            } else if (next_light == YELLOW) {
                printf("Next light: Yellow\n");
            } else if (next_light == GREEN) {
                printf("Next light: Green\n");
            } else if (next_light == PEDESTRIAN) {
                printf("Next light: Pedestrian\n");
            }
            break;
        case YELLOW:
            printf("Current light: Yellow\n");
            if (next_light == RED) {
                printf("Next light: Red\n");
            } else if (next_light == YELLOW) {
                printf("Next light: Yellow\n");
            } else if (next_light == GREEN) {
                printf("Next light: Green\n");
            } else if (next_light == PEDESTRIAN) {
                printf("Next light: Pedestrian\n");
            }
            break;
        case GREEN:
            printf("Current light: Green\n");
            if (next_light == RED) {
                printf("Next light: Red\n");
            } else if (next_light == YELLOW) {
                printf("Next light: Yellow\n");
            } else if (next_light == GREEN) {
                printf("Next light: Green\n");
            } else if (next_light == PEDESTRIAN) {
                printf("Next light: Pedestrian\n");
            }
            break;
        case PEDESTRIAN:
            printf("Current light: Pedestrian\n");
            if (next_light == RED) {
                printf("Next light: Red\n");
            } else if (next_light == YELLOW) {
                printf("Next light: Yellow\n");
            } else if (next_light == GREEN) {
                printf("Next light: Green\n");
            } else if (next_light == PEDESTRIAN) {
                printf("Next light: Pedestrian\n");
            }
            break;
    }

    *current_light = next_light;
}

int main() {
    int current_light = RED;

    while (1) {
        traffic_light_controller(&current_light);
        sleep(1);
    }

    return 0;
}