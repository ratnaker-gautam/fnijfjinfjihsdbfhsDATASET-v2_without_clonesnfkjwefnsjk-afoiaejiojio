//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define NUM_LANES 4
#define MAX_WAIT_TIME 10
#define MIN_GREEN_TIME 5

int main() {
    int lane_state[NUM_LANES] = {RED, RED, RED, RED};
    int lane_wait_time[NUM_LANES] = {0, 0, 0, 0};
    int lane_green_time[NUM_LANES] = {0, 0, 0, 0};
    int lane_index = 0;
    int lane_count = 0;
    int total_wait_time = 0;
    int total_green_time = 0;
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_LANES; i++) {
        lane_wait_time[i] = rand() % MAX_WAIT_TIME + 1;
        lane_green_time[i] = rand() % (MAX_WAIT_TIME - MIN_GREEN_TIME + 1) + MIN_GREEN_TIME;
    }

    while (1) {
        total_wait_time += lane_wait_time[lane_index];
        total_green_time += lane_green_time[lane_index];

        printf("Lane %d is red\n", lane_index + 1);
        fflush(stdout);
        sleep(lane_wait_time[lane_index]);

        printf("Lane %d is yellow\n", lane_index + 1);
        fflush(stdout);
        sleep(1);

        printf("Lane %d is green\n", lane_index + 1);
        fflush(stdout);
        sleep(lane_green_time[lane_index]);

        lane_index = (lane_index + 1) % NUM_LANES;
        lane_count++;

        if (lane_count >= 10) {
            for (i = 0; i < NUM_LANES; i++) {
                printf("Lane %d statistics:\n", i + 1);
                printf("  Total wait time: %d seconds\n", total_wait_time / (NUM_LANES * 10));
                printf("  Total green time: %d seconds\n", total_green_time / (NUM_LANES * 10));
            }
            total_wait_time = 0;
            total_green_time = 0;
            lane_count = 0;
        }
    }

    return 0;
}