//MISTRAL-7B DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define NUM_LIGHTS 9
#define TIME_PHASE_MS 500
#define TIME_DELAY_MS 1000

void print_state(int state[NUM_LIGHTS]) {
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%s   ", state[3 * i + j] == 1 ? "Green" : (state[3 * i + j] == 2 ? "Yellow" : "Red"));
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    int state[NUM_LIGHTS];
    int current_phase = 0;

    memset(state, 0, sizeof(state));

    while (1) {
        current_phase = (current_phase + 1) % 3;

        switch (current_phase) {
            case 0:
                for (int i = 0; i < NUM_LIGHTS; i += 3) {
                    state[i] = 1;
                }
                break;
            case 1:
                for (int i = 0; i < NUM_LIGHTS; i += 3) {
                    state[i] = 2;
                }
                usleep(TIME_PHASE_MS * 1000);

                for (int i = 0; i < NUM_LIGHTS; i += 3) {
                    state[i] = 1;
                }
                break;
            case 2:
                for (int i = 0; i < NUM_LIGHTS; i += 3) {
                    if (i < 3) {
                        state[i] = 1;
                    } else {
                        state[i] = 0;
                    }
                }
                usleep(TIME_PHASE_MS * 1000);

                for (int i = 0; i < NUM_LIGHTS; i += 3) {
                    if (i > 2 && i < 6) {
                        state[i] = 1;
                    } else {
                        state[i] = 0;
                    }
                }
                usleep(TIME_PHASE_MS * 1000);

                for (int i = 0; i < NUM_LIGHTS; i += 3) {
                    if (i > 5) {
                        state[i] = 1;
                    } else {
                        state[i] = 0;
                    }
                }
                usleep(TIME_PHASE_MS * 1000);

                for (int i = 0; i < NUM_LIGHTS; i += 3) {
                    state[i] = 0;
                }
                break;
        }

        print_state(state);
        usleep(TIME_DELAY_MS * 1000);
    }

    return 0;
}