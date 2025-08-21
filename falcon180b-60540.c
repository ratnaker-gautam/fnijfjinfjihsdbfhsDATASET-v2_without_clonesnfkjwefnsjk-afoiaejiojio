//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define NUM_LANES 4
#define NUM_CYCLES 5
#define NUM_SECONDS 5

#define LIGHT_DELAY 1

int main() {
    int light_state[NUM_LANES] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
    int cycle_count = 0;
    int lane_index = 0;
    time_t start_time, end_time;
    srand(time(NULL));

    start_time = time(NULL);

    while (cycle_count < NUM_CYCLES) {
        for (int i = 0; i < NUM_LANES; i++) {
            if (light_state[i] == RED_LIGHT) {
                light_state[i] = YELLOW_LIGHT;
            } else if (light_state[i] == YELLOW_LIGHT) {
                light_state[i] = GREEN_LIGHT;
            } else if (light_state[i] == GREEN_LIGHT) {
                light_state[i] = YELLOW_LIGHT;
            }
        }

        for (int i = 0; i < NUM_LANES; i++) {
            printf("Lane %d: ", i+1);
            switch (light_state[i]) {
                case RED_LIGHT:
                    printf("Red light\n");
                    break;
                case YELLOW_LIGHT:
                    printf("Yellow light\n");
                    break;
                case GREEN_LIGHT:
                    printf("Green light\n");
                    break;
            }
        }

        cycle_count++;
        lane_index = rand() % NUM_LANES;
        light_state[lane_index] = RED_LIGHT;

        end_time = time(NULL);
        if (difftime(end_time, start_time) >= NUM_SECONDS) {
            break;
        }

        for (int i = 0; i < LIGHT_DELAY; i++) {
            printf(".");
            fflush(stdout);
            usleep(100000);
        }
    }

    return 0;
}