//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define NUM_ROADS 4
#define TIME_PER_LIGHT 5 // seconds

int light_state[NUM_ROADS] = {RED_LIGHT};
int current_road = 0;

void change_light() {
    if (light_state[current_road] == RED_LIGHT) {
        light_state[current_road] = GREEN_LIGHT;
    } else if (light_state[current_road] == GREEN_LIGHT) {
        light_state[current_road] = YELLOW_LIGHT;
    } else if (light_state[current_road] == YELLOW_LIGHT) {
        light_state[current_road] = RED_LIGHT;
    }
}

int main() {
    srand(time(NULL));
    int road_index;

    for (int i = 0; i < NUM_ROADS; i++) {
        road_index = rand() % NUM_ROADS;
        light_state[road_index] = RED_LIGHT;
    }

    while (1) {
        for (int i = 0; i < NUM_ROADS; i++) {
            if (light_state[i] == RED_LIGHT) {
                printf("Road %d: Red light\n", i + 1);
            } else if (light_state[i] == YELLOW_LIGHT) {
                printf("Road %d: Yellow light\n", i + 1);
            } else if (light_state[i] == GREEN_LIGHT) {
                printf("Road %d: Green light\n", i + 1);
            }
        }

        change_light();
        printf("\n");

        for (int i = 0; i < NUM_ROADS; i++) {
            if (light_state[i] == RED_LIGHT) {
                printf("Road %d: Red light\n", i + 1);
            } else if (light_state[i] == YELLOW_LIGHT) {
                printf("Road %d: Yellow light\n", i + 1);
            } else if (light_state[i] == GREEN_LIGHT) {
                printf("Road %d: Green light\n", i + 1);
            }
        }

        usleep(TIME_PER_LIGHT * 1000000);
    }

    return 0;
}