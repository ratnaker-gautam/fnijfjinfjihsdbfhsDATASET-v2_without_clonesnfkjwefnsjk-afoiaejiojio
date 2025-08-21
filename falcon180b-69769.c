//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20

#define NUM_LANES 4

void start_traffic_light(void);
void stop_traffic_light(void);
void change_light(int lane);

int main(void) {
    start_traffic_light();

    while (1) {
        printf("Press any key to change the lights...\n");
        getchar();
        change_light(rand() % NUM_LANES);
    }

    stop_traffic_light();

    return 0;
}

void start_traffic_light(void) {
    printf("Traffic light started.\n");
}

void stop_traffic_light(void) {
    printf("Traffic light stopped.\n");
}

void change_light(int lane) {
    switch (lane) {
        case 0:
            printf("Lane 1: Green light.\n");
            break;
        case 1:
            printf("Lane 2: Green light.\n");
            break;
        case 2:
            printf("Lane 3: Green light.\n");
            break;
        case 3:
            printf("Lane 4: Green light.\n");
            break;
    }

    int red_light_duration = RED_LIGHT_DURATION;
    int yellow_light_duration = YELLOW_LIGHT_DURATION;
    int green_light_duration = GREEN_LIGHT_DURATION;

    printf("Red light in %d seconds...\n", red_light_duration);
    sleep(red_light_duration);

    printf("Yellow light in %d seconds...\n", yellow_light_duration);
    sleep(yellow_light_duration);

    printf("Green light in %d seconds...\n", green_light_duration);
    sleep(green_light_duration);
}