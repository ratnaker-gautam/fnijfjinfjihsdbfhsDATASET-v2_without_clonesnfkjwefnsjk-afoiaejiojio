//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

#define NUM_CYCLES 10

void traffic_light_controller(int num_cycles) {
    int current_cycle = 0;

    while (current_cycle < num_cycles) {
        printf("Traffic light cycle %d starting...\n", current_cycle + 1);
        fflush(stdout);

        switch (current_cycle % 3) {
            case 0:
                light_red();
                break;
            case 1:
                light_yellow();
                break;
            case 2:
                light_green();
                break;
        }

        current_cycle++;
        sleep(TOTAL_CYCLE_DURATION);
    }
}

void light_red() {
    printf("Red light is on...\n");
    fflush(stdout);
    sleep(RED_LIGHT_DURATION);
}

void light_yellow() {
    printf("Yellow light is on...\n");
    fflush(stdout);
    sleep(YELLOW_LIGHT_DURATION);
}

void light_green() {
    printf("Green light is on...\n");
    fflush(stdout);
    sleep(GREEN_LIGHT_DURATION);
}

int main() {
    traffic_light_controller(NUM_CYCLES);

    return 0;
}