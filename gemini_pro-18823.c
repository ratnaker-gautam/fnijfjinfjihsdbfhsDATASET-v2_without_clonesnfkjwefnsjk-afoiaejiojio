//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: mind-bending
#include <stdio.h>
#include <stdbool.h>
#include <time.h>

const char *STATE_NAMES[] = {
    "Red",
    "Yellow",
    "Green",
    "Flashing Red"
};

const int STATE_DURATION[] = {
    20,
    3,
    15,
    5
};

int main() {
    const int cycles = 2;
    const int simulation_speed = 1;
    bool is_flashing_red = false;
    int current_state = 0;
    time_t start_time = time(NULL);
    time_t current_time;

    printf("Traffic Light Controller Simulation\n");
    printf("===============================\n");
    printf("Number of Cycles: %d\n", cycles);
    printf("Simulation Speed: %d\n", simulation_speed);

    for (int i = 1; i <= cycles; i++) {
        current_time = time(NULL);
        if (difftime(current_time, start_time) >= STATE_DURATION[current_state] * simulation_speed) {
            start_time = current_time;
            current_state++;
            if (current_state >= 4) {
                current_state = 0;
                is_flashing_red = !is_flashing_red;
            }
        }

        printf("[Cycle %d] Current State: %s\n", i, STATE_NAMES[current_state]);
        if (is_flashing_red) {
            printf("Flashing Red: %s\n", STATE_NAMES[current_state]);
        }
    }

    printf("Simulation Completed\n");
    return 0;
}