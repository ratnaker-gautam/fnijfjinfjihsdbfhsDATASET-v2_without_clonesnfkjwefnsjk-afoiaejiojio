//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define RED 1
#define GREEN 2
#define YELLOW 3
#define WAIT 4
#define MAX_WAIT 10

int state[N];
int car_count[N];
int waiting_time[N];

void init() {
    for (int i = 0; i < N; i++) {
        state[i] = RED;
        car_count[i] = 0;
        waiting_time[i] = 0;
    }
}

void change_state(int i, int new_state) {
    if (new_state == RED) {
        printf("Intersection %d turns red.\n", i);
    } else if (new_state == GREEN) {
        printf("Intersection %d turns green.\n", i);
    } else if (new_state == YELLOW) {
        printf("Intersection %d turns yellow.\n", i);
    }
}

void car_arrives(int i) {
    if (state[i] == RED) {
        car_count[i]++;
        waiting_time[i] = 0;
    }
}

void car_leaves(int i) {
    if (state[i] == RED) {
        car_count[i]--;
        if (car_count[i] == 0) {
            state[i] = GREEN;
            printf("Intersection %d turns green.\n", i);
        }
    }
}

void time_passes(int i) {
    waiting_time[i]++;
    if (waiting_time[i] >= MAX_WAIT) {
        state[i] = GREEN;
        printf("Intersection %d turns green.\n", i);
    }
}

int main() {
    srand(time(NULL));
    init();

    for (int i = 0; i < N; i++) {
        int r = rand() % 3;
        car_arrives(i);
        for (int j = 0; j < r; j++) {
            time_passes(i);
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < 10; j++) {
            car_arrives(i);
            time_passes(i);
        }
    }

    return 0;
}