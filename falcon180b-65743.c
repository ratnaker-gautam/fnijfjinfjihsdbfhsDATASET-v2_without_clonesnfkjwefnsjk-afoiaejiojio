//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 15
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

void traffic_light_controller(int *current_light_state, int *light_duration_remaining) {
    switch (*current_light_state) {
        case 0: // Red light
            *light_duration_remaining = RED_LIGHT_DURATION;
            printf("Red light on\n");
            break;
        case 1: // Yellow light
            *light_duration_remaining = YELLOW_LIGHT_DURATION;
            printf("Yellow light on\n");
            break;
        case 2: // Green light
            *light_duration_remaining = GREEN_LIGHT_DURATION;
            printf("Green light on\n");
            break;
        default:
            printf("Invalid light state\n");
            exit(1);
    }
}

int main(int argc, char *argv[]) {
    int current_light_state = 0;
    int light_duration_remaining = 0;
    int total_cycle_duration = 0;
    int num_cycles = 0;

    srand(time(NULL));
    total_cycle_duration = rand() % TOTAL_CYCLE_DURATION + 1;

    while (1) {
        traffic_light_controller(&current_light_state, &light_duration_remaining);

        if (light_duration_remaining == 0) {
            traffic_light_controller(&current_light_state, &light_duration_remaining);
            num_cycles++;
        }

        if (num_cycles == 10) {
            printf("Traffic light cycle complete.\n");
            num_cycles = 0;
        }

        sleep(1);
    }

    return 0;
}