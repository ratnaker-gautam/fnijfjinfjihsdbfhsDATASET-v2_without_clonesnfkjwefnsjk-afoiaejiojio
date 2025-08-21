//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PED_CROSSING_TIME 10
#define VEHICLE_CROSSING_TIME 20
#define NUM_LANES 4

struct lane {
    int state;
    int countdown;
};

struct traffic_light {
    int current_state;
    int current_lane;
    int cycle_time;
    int countdown;
};

void init_traffic_light(struct traffic_light* tl) {
    tl->current_state = RED;
    tl->current_lane = 0;
    tl->cycle_time = 30;
    tl->countdown = tl->cycle_time;
}

void update_traffic_light(struct traffic_light* tl) {
    if (tl->countdown == 0) {
        tl->current_state = (tl->current_state + 1) % 3;
        tl->current_lane = (tl->current_lane + 1) % NUM_LANES;
        tl->countdown = tl->cycle_time;
    } else {
        tl->countdown--;
    }
}

void print_traffic_light(struct traffic_light* tl) {
    for (int i = 0; i < NUM_LANES; i++) {
        printf("%d ", tl->current_state);
    }
    printf("\n");
}

int main() {
    struct traffic_light tl;
    init_traffic_light(&tl);

    while (true) {
        print_traffic_light(&tl);
        update_traffic_light(&tl);
        sleep(1);
    }

    return 0;
}