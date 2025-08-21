//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define NUM_LANES 4
#define NUM_STEPS 10

int main() {
    int lanes[NUM_LANES];
    int current_step = 0;
    for (int i = 0; i < NUM_LANES; i++) {
        lanes[i] = RED;
    }

    while (1) {
        for (int i = 0; i < NUM_LANES; i++) {
            printf("Lane %d is currently %s\n", i + 1, (lanes[i] == RED)? "red" : (lanes[i] == YELLOW)? "yellow" : "green");
        }
        printf("\n");

        for (int i = 0; i < NUM_LANES; i++) {
            if (lanes[i] == RED) {
                lanes[i] = GREEN;
            } else if (lanes[i] == YELLOW) {
                lanes[i] = RED;
            } else if (lanes[i] == GREEN) {
                lanes[i] = YELLOW;
            }
        }

        for (int i = 0; i < NUM_STEPS; i++) {
            for (int j = 0; j < NUM_LANES; j++) {
                printf("Lane %d is currently %s\n", j + 1, (lanes[j] == RED)? "red" : (lanes[j] == YELLOW)? "yellow" : "green");
            }
            printf("\n");
            usleep(100000);
        }

        current_step++;
        if (current_step >= NUM_STEPS) {
            current_step = 0;
        }
    }

    return 0;
}