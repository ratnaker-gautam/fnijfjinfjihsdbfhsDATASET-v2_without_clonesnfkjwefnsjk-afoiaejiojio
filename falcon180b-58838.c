//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define DELAY 3
#define NUM_LIGHTS 4

int main() {
    int state[NUM_LIGHTS] = {RED, RED, RED, RED};
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d is currently %s\n", i+1, state[i] == RED? "red" : state[i] == YELLOW? "yellow" : "green");
    }

    while (1) {
        for (i = 0; i < NUM_LIGHTS; i++) {
            j = rand() % NUM_LIGHTS;

            if (i!= j) {
                state[i] = state[j];
            }

            printf("Light %d is currently %s\n", i+1, state[i] == RED? "red" : state[i] == YELLOW? "yellow" : "green");

            if (state[i] == RED) {
                printf("Traffic is stopped at light %d\n", i+1);
            } else if (state[i] == YELLOW) {
                printf("Traffic is slowing down at light %d\n", i+1);
            } else {
                printf("Traffic is moving at light %d\n", i+1);
            }
        }

        for (i = 0; i < NUM_LIGHTS; i++) {
            if (state[i] == RED) {
                printf("Light %d turns green\n", i+1);
                state[i] = GREEN;
            } else if (state[i] == GREEN) {
                printf("Light %d turns yellow\n", i+1);
                state[i] = YELLOW;
            } else {
                printf("Light %d turns red\n", i+1);
                state[i] = RED;
            }
        }

        sleep(DELAY);
    }

    return 0;
}