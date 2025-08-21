//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5
#define L 10
#define GREEN 1
#define RED 0

int state[N];
int count[N] = {0};
int wait[N] = {0};

void init() {
    for (int i = 0; i < N; i++) {
        state[i] = RED;
        wait[i] = rand() % 5;
    }
}

void update(int i) {
    if (state[i] == RED) {
        if (wait[i] == 0) {
            state[i] = GREEN;
            count[i]++;
        } else {
            wait[i]--;
        }
    } else {
        if (wait[i] == 0) {
            state[i] = RED;
        } else {
            wait[i]--;
        }
    }
}

void display(int i) {
    if (state[i] == GREEN) {
        printf("G");
    } else {
        printf("R");
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        for (int i = 0; i < N; i++) {
            update(i);
        }
        printf("\n");
        for (int i = 0; i < N; i++) {
            display(i);
        }
        printf("\n");
        for (int i = 0; i < N; i++) {
            if (count[i] > 20) {
                printf("Too much traffic on lane %d\n", i + 1);
                exit(0);
            }
        }
    }

    return 0;
}