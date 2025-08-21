//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define SLEEP_INTERVAL 1

int main() {
    int state = RED;
    int next_state = GREEN;
    int duration_seconds = 10;
    int current_time = 0;
    int start_time = 0;

    // Initialize random seed
    srand(time(NULL));

    // Start at a random time
    start_time = rand() % duration_seconds;
    current_time = start_time;

    printf("Traffic light started at %d seconds.\n", current_time);

    while (1) {
        // Update current time
        current_time++;

        // Check if it's time to change state
        if (current_time >= start_time + duration_seconds) {
            switch (next_state) {
                case RED:
                    printf("Traffic light turned red.\n");
                    next_state = GREEN;
                    break;
                case YELLOW:
                    printf("Traffic light turned yellow.\n");
                    next_state = RED;
                    break;
                case GREEN:
                    printf("Traffic light turned green.\n");
                    next_state = YELLOW;
                    break;
            }

            // Set state to next state
            state = next_state;

            // Update start time for next state
            start_time = current_time;
        }

        // Sleep for a short interval
        usleep(SLEEP_INTERVAL * 1000);
    }

    return 0;
}