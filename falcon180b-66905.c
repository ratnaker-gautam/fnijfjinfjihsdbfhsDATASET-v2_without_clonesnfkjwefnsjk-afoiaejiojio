//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DELAY 10 // in seconds
#define YELLOW_LIGHT_DELAY 5 // in seconds
#define GREEN_LIGHT_DELAY 15 // in seconds

#define NUM_ROWS 3
#define NUM_COLS 4

void print_light(int light) {
    switch (light) {
        case RED_LIGHT:
            printf("X");
            break;
        case YELLOW_LIGHT:
            printf("Y");
            break;
        case GREEN_LIGHT:
            printf("G");
            break;
        default:
            printf("N");
            break;
    }
}

void print_traffic_light(int light) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (light == RED_LIGHT) {
                printf("%d%d ", (i + 1), (j + 1));
            } else if (light == YELLOW_LIGHT) {
                printf("%d%d ", (i + 1), (j + 1));
            } else if (light == GREEN_LIGHT) {
                printf("%d%d ", (i + 1), (j + 1));
            } else {
                printf("%d%d ", (i + 1), (j + 1));
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int light = RED_LIGHT;

    while (1) {
        printf("Current light: ");
        print_light(light);
        printf("\n");

        usleep(100000); // sleep for 100ms

        if (light == RED_LIGHT) {
            light = YELLOW_LIGHT;
        } else if (light == YELLOW_LIGHT) {
            light = GREEN_LIGHT;
        } else if (light == GREEN_LIGHT) {
            light = RED_LIGHT;
        }

        printf("Next light: ");
        print_light(light);
        printf("\n");

        usleep(100000); // sleep for 100ms

        int delay = rand() % RED_LIGHT_DELAY + 1;
        printf("Delay for %d seconds\n", delay);
        usleep(1000000 * delay); // sleep for the delay time in microseconds
    }

    return 0;
}