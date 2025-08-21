//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define GREEN_TIME 10
#define YELLOW_TIME 5
#define RED_TIME 15

#define NUM_CYCLES 10

int main() {
    int cycle = 0;
    int light = RED;

    srand(time(NULL));

    while (cycle < NUM_CYCLES) {
        printf("Cycle %d:\n", cycle + 1);
        switch (light) {
            case RED:
                printf("Light is RED\n");
                break;
            case YELLOW:
                printf("Light is YELLOW\n");
                break;
            case GREEN:
                printf("Light is GREEN\n");
                break;
            default:
                printf("Invalid light\n");
                break;
        }

        int duration = rand() % (GREEN_TIME + YELLOW_TIME + RED_TIME) + 1;
        printf("Duration: %d seconds\n", duration);

        if (light == RED) {
            light = GREEN;
        } else if (light == YELLOW) {
            light = RED;
        } else {
            light = YELLOW;
        }

        cycle++;
    }

    return 0;
}