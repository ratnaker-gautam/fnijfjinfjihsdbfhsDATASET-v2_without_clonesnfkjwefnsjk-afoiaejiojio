//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define CYCLE_TIME 5
#define RED_TIME (CYCLE_TIME / 3)
#define YELLOW_TIME (CYCLE_TIME / 6)
#define GREEN_TIME (CYCLE_TIME - RED_TIME - YELLOW_TIME)

void traffic_light(int light) {
    switch (light) {
        case RED:
            printf("Red light\n");
            break;
        case YELLOW:
            printf("Yellow light\n");
            break;
        case GREEN:
            printf("Green light\n");
            break;
        default:
            printf("Invalid light\n");
            break;
    }
}

int main() {
    int light = RED;
    int cycle_count = 0;
    int current_time = RED_TIME;

    srand(time(NULL));

    while (1) {
        traffic_light(light);
        printf("Current cycle count: %d\n", cycle_count);

        if (current_time == RED_TIME) {
            light = YELLOW;
        } else if (current_time == YELLOW_TIME) {
            light = GREEN;
        } else if (current_time == GREEN_TIME) {
            light = RED;
        }

        current_time++;

        if (current_time == CYCLE_TIME) {
            current_time = 0;
            cycle_count++;
        }

        sleep(1);
    }

    return 0;
}