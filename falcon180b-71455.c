//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define NSEC_PER_SEC 1000000000L

int main() {
    int current_state = RED;
    int next_state = GREEN;
    int duration[3] = {10, 5, 15};
    int i = 0;
    int j = 0;
    time_t start_time, end_time;

    srand(time(NULL));

    printf("Traffic Light Controller\n");

    while(1) {
        start_time = time(NULL);
        for(j = 0; j < duration[current_state]; j++) {
            printf("%d ", current_state);
            fflush(stdout);
            usleep(duration[current_state] * NSEC_PER_SEC / 1000);
        }

        end_time = time(NULL);
        while(difftime(end_time, start_time) < 1) {
            end_time = time(NULL);
        }

        next_state = (current_state + 1) % 3;
        printf("\n");

        if(next_state == RED) {
            printf("Stopping...\n");
            usleep(2000000);
        } else if(next_state == YELLOW) {
            printf("Slowing down...\n");
            usleep(1000000);
        }

        current_state = next_state;
    }

    return 0;
}