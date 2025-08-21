//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 1
#define YELLOW 2
#define RED 3
#define PED 4
#define NUM_LANES 6

// Function prototypes
void init_lights(int *lights);
void start_lights(int *lights);
void change_lights(int *lights);
void add_pedestrian(int *lights, int lane);
void remove_pedestrian(int *lights, int lane);
void print_lights(int *lights);

int main() {
    int lights[NUM_LANES];
    int i, j;

    init_lights(lights);
    start_lights(lights);

    while (1) {
        for (i = 0; i < NUM_LANES; i++) {
            printf("%d ", lights[i]);
        }
        printf("\n");

        for (i = 0; i < NUM_LANES; i++) {
            if (lights[i] == GREEN) {
                change_lights(lights);
            }
        }

        usleep(100000);
    }

    return 0;
}

void init_lights(int *lights) {
    int i;

    for (i = 0; i < NUM_LANES; i++) {
        lights[i] = RED;
    }
}

void start_lights(int *lights) {
    int i;

    for (i = 0; i < NUM_LANES; i++) {
        lights[i] = GREEN;
    }
}

void change_lights(int *lights) {
    int i, j;

    for (i = 0; i < NUM_LANES; i++) {
        if (lights[i] == GREEN) {
            lights[i] = YELLOW;
        } else if (lights[i] == YELLOW) {
            lights[i] = RED;
        } else if (lights[i] == RED) {
            lights[i] = GREEN;
        }
    }
}

void add_pedestrian(int *lights, int lane) {
    lights[lane] = PED;
}

void remove_pedestrian(int *lights, int lane) {
    lights[lane] = GREEN;
}

void print_lights(int *lights) {
    int i;

    for (i = 0; i < NUM_LANES; i++) {
        if (lights[i] == GREEN) {
            printf("G ");
        } else if (lights[i] == YELLOW) {
            printf("Y ");
        } else if (lights[i] == RED) {
            printf("R ");
        } else if (lights[i] == PED) {
            printf("P ");
        }
    }
}