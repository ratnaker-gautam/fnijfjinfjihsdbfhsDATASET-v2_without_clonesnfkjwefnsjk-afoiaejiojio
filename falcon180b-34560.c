//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PED_REQUEST 3
#define EMERGENCY_REQUEST 4
#define NUM_LANES 4

int state[NUM_LANES];
int timer[NUM_LANES];

void initialize() {
    for (int i = 0; i < NUM_LANES; i++) {
        state[i] = GREEN;
        timer[i] = 0;
    }
}

void change_state(int lane, int new_state) {
    if (new_state == RED) {
        printf("Lane %d turns red\n", lane);
    } else if (new_state == YELLOW) {
        printf("Lane %d turns yellow\n", lane);
    } else if (new_state == GREEN) {
        printf("Lane %d turns green\n", lane);
    }
    state[lane] = new_state;
}

void timer_tick(int lane) {
    if (state[lane] == GREEN) {
        if (timer[lane] == 0) {
            printf("Pedestrian request on lane %d\n", lane);
            state[lane] = PED_REQUEST;
        } else if (timer[lane] == 10) {
            printf("Emergency request on lane %d\n", lane);
            state[lane] = EMERGENCY_REQUEST;
        } else {
            printf("Lane %d turns red\n", lane);
            state[lane] = RED;
        }
    } else if (state[lane] == PED_REQUEST) {
        printf("Lane %d turns red\n", lane);
        state[lane] = RED;
    } else if (state[lane] == EMERGENCY_REQUEST) {
        printf("Lane %d turns green\n", lane);
        state[lane] = GREEN;
    }
    timer[lane]++;
}

int main() {
    initialize();
    for (int i = 0; i < NUM_LANES; i++) {
        for (int j = 0; j < 15; j++) {
            timer_tick(i);
            usleep(100000);
        }
    }
    return 0;
}