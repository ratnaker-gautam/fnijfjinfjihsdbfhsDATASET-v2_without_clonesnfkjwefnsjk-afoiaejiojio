//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define NUM_LANES 4
#define LANE_DELAY 3
#define PED_DELAY 10
#define PED_TIME 30

int lane_status[NUM_LANES] = {0};
int ped_status[NUM_LANES] = {0};
int lane_index = 0;
int ped_index = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_LANES; i++) {
        lane_status[i] = rand() % 3;
        ped_status[i] = 0;
    }
}

void change_lane_status(int index) {
    lane_status[index] = rand() % 3;
    ped_status[index] = 0;
}

void change_ped_status(int index) {
    ped_status[index] = rand() % 2;
}

void print_lane_status() {
    for (int i = 0; i < NUM_LANES; i++) {
        printf("Lane %d: ", i + 1);
        if (lane_status[i] == RED) {
            printf("Red\n");
        } else if (lane_status[i] == YELLOW) {
            printf("Yellow\n");
        } else {
            printf("Green\n");
        }
    }
}

void print_ped_status() {
    for (int i = 0; i < NUM_LANES; i++) {
        if (ped_status[i] == 1) {
            printf("Pedestrian crossing lane %d\n", i + 1);
        }
    }
}

int main() {
    init();
    while (1) {
        print_lane_status();
        print_ped_status();
        sleep(1);
        change_lane_status(lane_index);
        lane_index = (lane_index + 1) % NUM_LANES;
        change_ped_status(ped_index);
        ped_index = (ped_index + 1) % NUM_LANES;
    }
    return 0;
}