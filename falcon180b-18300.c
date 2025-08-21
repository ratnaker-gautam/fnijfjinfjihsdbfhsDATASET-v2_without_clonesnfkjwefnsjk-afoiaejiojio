//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_GREEN_LIGHT 3
#define PEDESTRIAN_RED_LIGHT 4

int light_state = RED_LIGHT;
int pedestrian_light_state = PEDESTRIAN_RED_LIGHT;
int cycle_time = 30;
int pedestrian_cycle_time = 10;
int current_time = 0;
int pedestrian_current_time = 0;

void update_time() {
    current_time++;
    pedestrian_current_time++;
}

void change_light() {
    if (light_state == RED_LIGHT) {
        light_state = GREEN_LIGHT;
    } else if (light_state == GREEN_LIGHT) {
        light_state = YELLOW_LIGHT;
    } else if (light_state == YELLOW_LIGHT) {
        light_state = RED_LIGHT;
    }
}

void change_pedestrian_light() {
    if (pedestrian_light_state == PEDESTRIAN_RED_LIGHT) {
        pedestrian_light_state = PEDESTRIAN_GREEN_LIGHT;
    } else if (pedestrian_light_state == PEDESTRIAN_GREEN_LIGHT) {
        pedestrian_light_state = PEDESTRIAN_RED_LIGHT;
    }
}

int main() {
    srand(time(NULL));
    int start_time = rand() % 100;
    current_time = start_time;
    pedestrian_current_time = start_time + cycle_time;

    while (1) {
        update_time();

        if (current_time == cycle_time) {
            change_light();
            current_time = 0;
        }

        if (pedestrian_current_time == pedestrian_cycle_time) {
            change_pedestrian_light();
            pedestrian_current_time = 0;
        }

        printf("Current light state: %d\n", light_state);
        printf("Current pedestrian light state: %d\n", pedestrian_light_state);
        printf("Time remaining for green light: %d\n", cycle_time - current_time);
        printf("Time remaining for red light: %d\n", pedestrian_cycle_time - pedestrian_current_time);
        printf("\n");

        sleep(1);
    }

    return 0;
}