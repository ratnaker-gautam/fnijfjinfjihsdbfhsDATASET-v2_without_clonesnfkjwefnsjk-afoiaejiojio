//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)
#define NUM_CYCLES 10

void traffic_light_controller() {
    int current_light = 0;
    int current_cycle = 0;

    while (current_cycle < NUM_CYCLES) {
        switch (current_light) {
            case 0:
                printf("Red light on...\n");
                fflush(stdout);
                break;
            case 1:
                printf("Yellow light on...\n");
                fflush(stdout);
                break;
            case 2:
                printf("Green light on...\n");
                fflush(stdout);
                break;
        }

        if (current_light == 2) {
            current_light = 0;
        } else {
            current_light++;
        }

        sleep(1);

        if (current_cycle == NUM_CYCLES - 1) {
            printf("Traffic light controller finished.\n");
        }

        current_cycle++;
    }
}

int main() {
    srand(time(NULL));

    int num_red_lights = rand() % 5 + 1;
    int num_yellow_lights = rand() % 5 + 1;
    int num_green_lights = rand() % 5 + 1;

    printf("Traffic light controller starting...\n");

    for (int i = 0; i < num_red_lights; i++) {
        traffic_light_controller();
    }

    for (int i = 0; i < num_yellow_lights; i++) {
        traffic_light_controller();
    }

    for (int i = 0; i < num_green_lights; i++) {
        traffic_light_controller();
    }

    return 0;
}