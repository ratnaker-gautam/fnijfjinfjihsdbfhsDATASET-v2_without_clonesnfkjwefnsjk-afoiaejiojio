//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LANES 4
#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20

// Function prototypes
void start_traffic_light(int lane);
void stop_traffic_light(int lane);
void update_traffic_light(int lane);

int main() {
    int lane;

    srand(time(0));

    for (lane = 1; lane <= NUM_LANES; lane++) {
        start_traffic_light(lane);
    }

    while (1) {
        printf("Press any key to change the traffic light...\n");
        getchar();

        lane = rand() % NUM_LANES + 1;
        stop_traffic_light(lane);
        update_traffic_light(lane);
    }

    return 0;
}

void start_traffic_light(int lane) {
    printf("Starting traffic light for lane %d...\n", lane);
}

void stop_traffic_light(int lane) {
    printf("Stopping traffic light for lane %d...\n", lane);
}

void update_traffic_light(int lane) {
    int light_duration = rand() % (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION) + 1;

    if (light_duration <= RED_LIGHT_DURATION) {
        printf("Traffic light for lane %d is red...\n", lane);
    } else if (light_duration <= RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION) {
        printf("Traffic light for lane %d is yellow...\n", lane);
    } else {
        printf("Traffic light for lane %d is green...\n", lane);
    }

    sleep(light_duration);
}