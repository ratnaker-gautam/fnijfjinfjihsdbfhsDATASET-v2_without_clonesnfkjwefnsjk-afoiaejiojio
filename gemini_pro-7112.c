//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CAR_MAX_SPEED 100  // km/h
#define CAR_MAX_TURN 30   // degrees

typedef struct {
    int speed;
    int turn;
} CarState;

void initCarState(CarState *state) {
    state->speed = 0;
    state->turn = 0;
}

void updateCarState(CarState *state, int throttle, int steering) {
    state->speed += throttle;
    if (state->speed < 0) {
        state->speed = 0;
    } else if (state->speed > CAR_MAX_SPEED) {
        state->speed = CAR_MAX_SPEED;
    }

    state->turn += steering;
    if (state->turn < -CAR_MAX_TURN) {
        state->turn = -CAR_MAX_TURN;
    } else if (state->turn > CAR_MAX_TURN) {
        state->turn = CAR_MAX_TURN;
    }
}

void printCarState(CarState *state) {
    printf("Speed: %d km/h\n", state->speed);
    printf("Turn: %d degrees\n", state->turn);
}

int main() {
    srand(time(NULL));

    CarState carState;
    initCarState(&carState);

    while (1) {
        int throttle = rand() % 10;  // random throttle value between 0 and 9
        int steering = rand() % 10;  // random steering value between 0 and 9

        updateCarState(&carState, throttle, steering);
        printCarState(&carState);

        sleep(1);
    }

    return 0;
}