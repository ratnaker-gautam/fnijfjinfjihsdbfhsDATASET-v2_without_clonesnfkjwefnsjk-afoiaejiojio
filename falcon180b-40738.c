//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

void traffic_light_controller(int *current_light) {
    int next_light = (*current_light + 1) % 3;

    switch (*current_light) {
        case RED_LIGHT:
            printf("Current light: Red\n");
            printf("Next light: ");

            if (next_light == GREEN_LIGHT) {
                printf("Green\n");
            } else {
                printf("Yellow\n");
            }

            break;

        case YELLOW_LIGHT:
            printf("Current light: Yellow\n");
            printf("Next light: ");

            if (next_light == GREEN_LIGHT) {
                printf("Green\n");
            } else {
                printf("Red\n");
            }

            break;

        case GREEN_LIGHT:
            printf("Current light: Green\n");
            printf("Next light: ");

            if (next_light == YELLOW_LIGHT) {
                printf("Yellow\n");
            } else {
                printf("Red\n");
            }

            break;
    }

    *current_light = next_light;
}

int main() {
    int current_light = RED_LIGHT;
    int total_cycles = 10;

    srand(time(NULL));

    while (total_cycles-- > 0) {
        traffic_light_controller(&current_light);
        printf("\n");

        usleep(TOTAL_CYCLE_DURATION * 1000000);
    }

    return 0;
}