//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    int state = RED;
    int cycle_time = 5; // in seconds
    int current_time = 0;
    int timer_id;
    int i;

    srand(time(0));

    for (i = 0; i < 50; i++) {
        printf("*");
    }
    printf("\n");

    printf("Welcome to the Traffic Light Controller!\n");

    while (1) {
        printf("Current state: ");
        switch (state) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
        }

        if (state == RED) {
            state = GREEN;
        } else if (state == GREEN) {
            state = YELLOW;
        } else {
            state = RED;
        }

        printf("Next state: ");
        switch (state) {
            case RED:
                printf("Green\n");
                break;
            case YELLOW:
                printf("Red\n");
                break;
            case GREEN:
                printf("Yellow\n");
                break;
        }

        current_time = rand() % cycle_time + 1;
        printf("Current time: %d seconds\n", current_time);

        if (state == RED) {
            printf("Stop!\n");
        } else if (state == YELLOW) {
            printf("Slow down!\n");
        } else {
            printf("Go!\n");
        }

        printf("\n");
        usleep(1000000 * current_time);
    }

    return 0;
}