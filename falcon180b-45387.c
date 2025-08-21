//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define DURATION 5
#define DELAY 1

int main() {
    int state = RED;
    int duration_counter = 0;
    time_t start_time, end_time;
    struct tm* start_tm, *end_tm;

    srand(time(NULL));

    start_time = time(NULL);
    start_tm = localtime(&start_time);

    while (1) {
        end_time = time(NULL);
        end_tm = localtime(&end_time);

        if (state == RED) {
            printf("Traffic light is red.\n");
            duration_counter++;
            if (duration_counter == DURATION) {
                state = GREEN;
                duration_counter = 0;
                printf("Traffic light turned green.\n");
            }
        } else if (state == YELLOW) {
            printf("Traffic light is yellow.\n");
            duration_counter++;
            if (duration_counter == DURATION) {
                state = RED;
                duration_counter = 0;
                printf("Traffic light turned red.\n");
            }
        } else if (state == GREEN) {
            printf("Traffic light is green.\n");
            duration_counter++;
            if (duration_counter == DURATION) {
                state = YELLOW;
                duration_counter = 0;
                printf("Traffic light turned yellow.\n");
            }
        }

        if (state == RED) {
            printf("Pedestrians can cross.\n");
        } else {
            printf("Cars can go.\n");
        }

        fflush(stdout);
        usleep(DELAY * 1000000);
    }

    return 0;
}