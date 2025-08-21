//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SECONDS_PER_CYCLE 120
#define TOTAL_CYCLES 10
#define RED_SECONDS 40
#define YELLOW_SECONDS 4
#define GREEN_SECONDS (SECONDS_PER_CYCLE - RED_SECONDS - YELLOW_SECONDS)

enum TrafficLightState {
    RED,
    YELLOW,
    GREEN
};

void print_state(enum TrafficLightState state) {
    switch (state) {
        case RED:
            printf("RED\n");
            break;
        case YELLOW:
            printf("YELLOW\n");
            break;
        case GREEN:
            printf("GREEN\n");
            break;
    }
}

int main() {
    enum TrafficLightState current_state = RED;
    int cycle_count = 0;

    srand(time(NULL));

    while (cycle_count < TOTAL_CYCLES) {
        int random_seconds = rand() % SECONDS_PER_CYCLE;
        if (random_seconds < RED_SECONDS) {
            current_state = RED;
        } else if (random_seconds < RED_SECONDS + YELLOW_SECONDS) {
            current_state = YELLOW;
        } else {
            current_state = GREEN;
        }

        printf("Cycle %d:\n", cycle_count + 1);
        print_state(current_state);
        sleep(random_seconds);

        cycle_count++;
    }

    return 0;
}