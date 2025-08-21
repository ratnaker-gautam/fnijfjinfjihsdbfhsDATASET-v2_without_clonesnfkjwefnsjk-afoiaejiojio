//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define INTERSECTION_SIZE 2
#define INTERSECTION_ROADS 4
#define LIGHT_CYCLE_SECONDS 60

int light_cycle_time = LIGHT_CYCLE_SECONDS;
int current_light = RED_LIGHT;
int light_time = 0;
int intersection_size = INTERSECTION_SIZE;
int intersection_roads = INTERSECTION_ROADS;
int lights[INTERSECTION_ROADS][INTERSECTION_ROADS];

void initialize_lights() {
    int i, j;
    for (i = 0; i < intersection_roads; i++) {
        for (j = 0; j < intersection_roads; j++) {
            lights[i][j] = RED_LIGHT;
        }
    }
}

void print_lights() {
    int i, j;
    for (i = 0; i < intersection_roads; i++) {
        for (j = 0; j < intersection_roads; j++) {
            printf("%d ", lights[i][j]);
        }
        printf("\n");
    }
}

void update_lights() {
    int i, j;
    for (i = 0; i < intersection_roads; i++) {
        for (j = 0; j < intersection_roads; j++) {
            switch (lights[i][j]) {
                case RED_LIGHT:
                    if (light_time == 0) {
                        lights[i][j] = GREEN_LIGHT;
                    }
                    break;
                case GREEN_LIGHT:
                    if (light_time == light_cycle_time - 1) {
                        lights[i][j] = YELLOW_LIGHT;
                    }
                    break;
                case YELLOW_LIGHT:
                    if (light_time == light_cycle_time - 2) {
                        lights[i][j] = RED_LIGHT;
                    }
                    break;
            }
        }
    }
}

void main() {
    int i, j;
    srand(time(NULL));
    initialize_lights();
    while (1) {
        print_lights();
        update_lights();
        light_time++;
        if (light_time == light_cycle_time) {
            light_time = 0;
        }
        usleep(1000000);
    }
}