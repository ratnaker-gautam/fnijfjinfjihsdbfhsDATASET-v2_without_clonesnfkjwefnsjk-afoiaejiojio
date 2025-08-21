//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define SECONDS_PER_MINUTE 60
#define SECONDS_PER_YELLOW 5
#define SECONDS_PER_RED_YELLOW 1
#define SECONDS_PER_GREEN 25

int main() {
    int state = GREEN;
    int time_left = SECONDS_PER_GREEN;
    int time_passed = 0;

    while (1) {
        printf("Current state: %d\n", state);
        printf("Time left: %d seconds\n", time_left);
        fflush(stdout);

        if (state == GREEN) {
            if (time_left == 0) {
                state = YELLOW;
                time_left = SECONDS_PER_YELLOW;
            } else {
                time_passed = time_left % SECONDS_PER_GREEN;
                time_left -= time_passed;
            }
        } else if (state == YELLOW) {
            if (time_left == 0) {
                state = RED;
                time_left = SECONDS_PER_RED_YELLOW;
            } else {
                time_passed = time_left % SECONDS_PER_YELLOW;
                time_left -= time_passed;
            }
        } else if (state == RED) {
            if (time_left == 0) {
                state = GREEN;
                time_left = SECONDS_PER_GREEN;
            } else {
                time_passed = time_left % SECONDS_PER_RED_YELLOW;
                time_left -= time_passed;
            }
        }

        sleep(1);
    }

    return 0;
}