//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_MOTORS 4
#define MAX_SPEED 100
#define MIN_SPEED -100
#define TICKS_PER_REV 1000

struct motor_state {
    int speed;
    int position;
    int target_position;
};

void *motor_thread(void *arg) {
    struct motor_state *state = (struct motor_state *) arg;

    while (1) {
        if (state->target_position!= state->position) {
            int direction = state->target_position > state->position? 1 : -1;
            int distance = abs(state->target_position - state->position);
            int ticks_per_move = TICKS_PER_REV / distance;

            state->speed = direction * MAX_SPEED / ticks_per_move;
        } else {
            state->speed = 0;
        }

        usleep(10000); // 10ms

        state->position += state->speed;

        if (state->position > state->target_position) {
            state->position = state->target_position;
        } else if (state->position < state->target_position) {
            state->position = state->target_position;
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_MOTORS];
    struct motor_state states[NUM_MOTORS];

    for (int i = 0; i < NUM_MOTORS; i++) {
        states[i].speed = 0;
        states[i].position = 0;
        states[i].target_position = 0;

        pthread_create(&threads[i], NULL, motor_thread, &states[i]);
    }

    while (1) {
        for (int i = 0; i < NUM_MOTORS; i++) {
            states[i].target_position = rand() % 200 - 100;
        }

        sleep(1); // 1s
    }

    return 0;
}