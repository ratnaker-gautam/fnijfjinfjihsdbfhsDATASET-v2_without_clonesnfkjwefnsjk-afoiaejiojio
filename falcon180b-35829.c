//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void initialize(int* green_time, int* yellow_time, int* red_time);
void update_lights(int* green_time, int* yellow_time, int* red_time);
void cycle_lights(int* green_time, int* yellow_time, int* red_time);

int main() {
    int green_time, yellow_time, red_time;
    initialize(&green_time, &yellow_time, &red_time);
    while (1) {
        update_lights(&green_time, &yellow_time, &red_time);
        cycle_lights(&green_time, &yellow_time, &red_time);
        sleep(1);
    }
    return 0;
}

void initialize(int* green_time, int* yellow_time, int* red_time) {
    *green_time = 30;
    *yellow_time = 5;
    *red_time = 25;
    printf("Initializing traffic light...\n");
    printf("Green light: %d seconds\n", *green_time);
    printf("Yellow light: %d seconds\n", *yellow_time);
    printf("Red light: %d seconds\n", *red_time);
}

void update_lights(int* green_time, int* yellow_time, int* red_time) {
    if (*green_time > 0) {
        *green_time -= 1;
    } else {
        *green_time = *yellow_time;
        if (*yellow_time > 0) {
            *yellow_time -= 1;
        } else {
            *yellow_time = *red_time;
            if (*red_time > 0) {
                *red_time -= 1;
            } else {
                *red_time = *green_time;
            }
        }
    }
}

void cycle_lights(int* green_time, int* yellow_time, int* red_time) {
    printf("\nCycle complete: ");
    if (*green_time == 30) {
        printf("Green light\n");
    } else if (*green_time == 25) {
        printf("Yellow light\n");
    } else if (*green_time == 20) {
        printf("Red light\n");
    }
}