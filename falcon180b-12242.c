//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3
#define TIMER 4

#define INTERSECTION_SIZE 4
#define PED_CROSSING_TIME 10
#define PED_WAIT_TIME 20
#define TRAFFIC_LIGHT_CYCLE_TIME 30

int current_state;
int timer;
int pedestrian_crossing_time;
int traffic_light_cycle_time;
int intersection[INTERSECTION_SIZE];

void initialize() {
    current_state = RED;
    timer = TIMER;
    pedestrian_crossing_time = PED_CROSSING_TIME;
    traffic_light_cycle_time = TRAFFIC_LIGHT_CYCLE_TIME;
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        intersection[i] = RED;
    }
}

void change_state() {
    if (current_state == RED) {
        current_state = GREEN;
        for (int i = 0; i < INTERSECTION_SIZE; i++) {
            intersection[i] = GREEN;
        }
    } else if (current_state == GREEN) {
        current_state = YELLOW;
        for (int i = 0; i < INTERSECTION_SIZE; i++) {
            intersection[i] = YELLOW;
        }
    } else if (current_state == YELLOW) {
        current_state = RED;
        for (int i = 0; i < INTERSECTION_SIZE; i++) {
            intersection[i] = RED;
        }
    } else if (current_state == PEDESTRIAN) {
        for (int i = 0; i < INTERSECTION_SIZE; i++) {
            intersection[i] = RED;
        }
        current_state = RED;
    }
}

void timer_handler() {
    if (current_state == RED) {
        timer--;
        if (timer == 0) {
            change_state();
        }
    } else if (current_state == GREEN) {
        timer--;
        if (timer == 0) {
            change_state();
        }
    } else if (current_state == YELLOW) {
        timer--;
        if (timer == 0) {
            change_state();
        }
    } else if (current_state == PEDESTRIAN) {
        timer--;
        if (timer == 0) {
            pedestrian_crossing_time--;
            if (pedestrian_crossing_time == 0) {
                change_state();
            }
        }
    }
}

void pedestrian_handler() {
    if (current_state == RED) {
        pedestrian_crossing_time = PED_CROSSING_TIME;
        current_state = PEDESTRIAN;
        for (int i = 0; i < INTERSECTION_SIZE; i++) {
            intersection[i] = RED;
        }
    }
}

int main() {
    initialize();
    while (1) {
        timer_handler();
        pedestrian_handler();
        for (int i = 0; i < INTERSECTION_SIZE; i++) {
            printf("%d ", intersection[i]);
        }
        printf("\n");
        sleep(1);
    }
    return 0;
}