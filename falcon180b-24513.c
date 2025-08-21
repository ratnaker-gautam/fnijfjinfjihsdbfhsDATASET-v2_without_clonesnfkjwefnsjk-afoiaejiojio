//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 1000
#define GRAVITY 9.81
#define TIME_STEP 0.01
#define DAMPING 0.5
#define INITIAL_HEIGHT 50

double position[SIZE];
double velocity[SIZE];
double acceleration[SIZE];

void init() {
    for (int i = 0; i < SIZE; i++) {
        position[i] = INITIAL_HEIGHT;
        velocity[i] = 0;
        acceleration[i] = 0;
    }
}

void update() {
    for (int i = 0; i < SIZE; i++) {
        acceleration[i] = GRAVITY - DAMPING * velocity[i];
        velocity[i] += acceleration[i] * TIME_STEP;
        position[i] += velocity[i] * TIME_STEP;
    }
}

void print() {
    for (int i = 0; i < SIZE; i++) {
        printf("%f\n", position[i]);
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        update();
        print();
        system("clear");
        usleep(100000);
    }

    return 0;
}