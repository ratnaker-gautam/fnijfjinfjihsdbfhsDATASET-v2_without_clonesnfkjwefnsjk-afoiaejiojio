//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define INTERSECTION_1 0
#define INTERSECTION_2 1
#define INTERSECTION_3 2
#define INTERSECTION_4 3

#define NUM_INTERSECTIONS 4
#define RED_LIGHT_DURATION 20
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 30

#define TOTAL_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

int light_state[NUM_INTERSECTIONS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
int intersection_index = 0;

void update_light(int intersection) {
    if (light_state[intersection] == RED_LIGHT) {
        light_state[intersection] = GREEN_LIGHT;
    } else if (light_state[intersection] == GREEN_LIGHT) {
        light_state[intersection] = YELLOW_LIGHT;
    } else if (light_state[intersection] == YELLOW_LIGHT) {
        light_state[intersection] = RED_LIGHT;
    }
}

void change_light() {
    update_light(intersection_index);
    intersection_index = (intersection_index + 1) % NUM_INTERSECTIONS;
}

void cycle_lights() {
    while (1) {
        for (int i = 0; i < NUM_INTERSECTIONS; i++) {
            printf("Intersection %d: ", i);
            if (light_state[i] == RED_LIGHT) {
                printf("RED\n");
            } else if (light_state[i] == YELLOW_LIGHT) {
                printf("YELLOW\n");
            } else if (light_state[i] == GREEN_LIGHT) {
                printf("GREEN\n");
            }
        }
        change_light();
        sleep(TOTAL_DURATION);
    }
}

int main() {
    cycle_lights();
    return 0;
}