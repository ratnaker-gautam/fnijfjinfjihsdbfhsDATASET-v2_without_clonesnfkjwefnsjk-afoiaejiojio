//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define DURATION_RED 10
#define DURATION_YELLOW 3
#define DURATION_GREEN 20

int main() {
    int current_state = RED;
    int duration_counter = 0;
    time_t start_time, end_time;

    srand(time(NULL));

    start_time = time(NULL);

    while (1) {
        switch (current_state) {
            case RED:
                printf("Traffic light is red.\n");
                duration_counter = 0;
                break;
            case YELLOW:
                printf("Traffic light is yellow.\n");
                duration_counter = 0;
                break;
            case GREEN:
                printf("Traffic light is green.\n");
                duration_counter = 0;
                break;
            default:
                printf("Invalid traffic light state.\n");
        }

        duration_counter++;

        if (duration_counter == DURATION_RED) {
            current_state = YELLOW;
        } else if (duration_counter == DURATION_YELLOW) {
            current_state = GREEN;
        } else if (duration_counter == DURATION_GREEN) {
            current_state = RED;
        }

        end_time = time(NULL);
        if (difftime(end_time, start_time) >= 60) {
            start_time = end_time;
            printf("Cycle complete.\n");
        }

        sleep(1);
    }

    return 0;
}