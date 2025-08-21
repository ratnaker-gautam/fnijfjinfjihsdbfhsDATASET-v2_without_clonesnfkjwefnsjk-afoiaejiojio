//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define TIME_RED 5
#define TIME_YELLOW 2
#define TIME_GREEN 7

int main() {
    int state = RED;
    time_t start_time = time(NULL);

    while (1) {
        time_t current_time = time(NULL);
        int time_elapsed = difftime(current_time, start_time);

        if (state == RED) {
            if (time_elapsed >= TIME_RED) {
                state = YELLOW;
                printf("Traffic light changes to yellow\n");
            }
        } else if (state == YELLOW) {
            if (time_elapsed >= TIME_YELLOW) {
                state = GREEN;
                printf("Traffic light changes to green\n");
            }
        } else if (state == GREEN) {
            if (time_elapsed >= TIME_GREEN) {
                state = RED;
                printf("Traffic light changes to red\n");
            }
        }

        if (state == RED) {
            printf("Current state: RED\n");
        } else if (state == YELLOW) {
            printf("Current state: YELLOW\n");
        } else if (state == GREEN) {
            printf("Current state: GREEN\n");
        }

        sleep(1);
    }

    return 0;
}