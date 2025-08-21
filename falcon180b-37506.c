//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define NUM_LANES 4
#define DURATION 5

int main() {
    int i, j;
    time_t start_time, end_time;
    bool is_red[NUM_LANES] = {true, true, true, true};
    bool is_green[NUM_LANES] = {false, false, false, false};
    bool is_yellow[NUM_LANES] = {false, false, false, false};

    printf("Traffic Light Controller\n");
    printf("------------------------\n");

    for (i = 0; i < NUM_LANES; i++) {
        printf("Lane %d: ", i + 1);
    }

    start_time = time(NULL);
    srand(start_time);

    while (true) {
        for (j = 0; j < DURATION; j++) {
            for (i = 0; i < NUM_LANES; i++) {
                if (is_red[i]) {
                    if (j == 0) {
                        is_red[i] = false;
                        is_green[i] = true;
                    }
                } else if (is_green[i]) {
                    if (j == DURATION - 1) {
                        is_green[i] = false;
                        is_yellow[i] = true;
                    }
                } else if (is_yellow[i]) {
                    if (j == DURATION - 1) {
                        is_yellow[i] = false;
                        is_red[i] = true;
                    }
                }
            }
            printf("\r");
            for (i = 0; i < NUM_LANES; i++) {
                if (is_red[i]) {
                    printf("  ");
                } else if (is_green[i]) {
                    printf("  ");
                } else if (is_yellow[i]) {
                    printf("  ");
                }
            }
            printf("\n");
            fflush(stdout);
            usleep(100000);
        }
    }

    return 0;
}