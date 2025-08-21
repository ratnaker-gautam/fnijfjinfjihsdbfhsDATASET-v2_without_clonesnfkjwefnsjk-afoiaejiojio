//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN_RED 4
#define PEDESTRIAN_GREEN 5

#define INTERSECTION_SIZE 4
#define PEDESTRIAN_INTERVAL 10
#define CYCLE_TIME 1000

int traffic_lights[INTERSECTION_SIZE][3];
int pedestrian_lights[INTERSECTION_SIZE];
int current_cycle = 0;
int current_pedestrian_cycle = 0;
int current_pedestrian_light = 0;

void initialize_traffic_lights() {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        traffic_lights[i][0] = RED;
        traffic_lights[i][1] = RED;
        traffic_lights[i][2] = RED;
        pedestrian_lights[i] = PEDESTRIAN_RED;
    }
}

void change_lights(int direction) {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        if (direction == 0) {
            traffic_lights[i][0] = RED;
            traffic_lights[i][1] = GREEN;
            traffic_lights[i][2] = RED;
        } else {
            traffic_lights[i][0] = GREEN;
            traffic_lights[i][1] = RED;
            traffic_lights[i][2] = RED;
        }
    }
}

void change_pedestrian_lights() {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        pedestrian_lights[i] = (pedestrian_lights[i] == PEDESTRIAN_RED)? PEDESTRIAN_GREEN : PEDESTRIAN_RED;
    }
}

void print_traffic_lights() {
    for (int i = 0; i < INTERSECTION_SIZE; i++) {
        printf("Intersection %d:\n", i + 1);
        printf("Traffic light: ");
        if (traffic_lights[i][0] == RED) {
            printf("Red\n");
        } else if (traffic_lights[i][0] == YELLOW) {
            printf("Yellow\n");
        } else {
            printf("Green\n");
        }
        printf("Pedestrian light: ");
        if (pedestrian_lights[i] == PEDESTRIAN_RED) {
            printf("Red\n");
        } else {
            printf("Green\n");
        }
    }
}

int main() {
    srand(time(NULL));
    initialize_traffic_lights();

    while (1) {
        change_lights(rand() % 2);
        change_pedestrian_lights();
        print_traffic_lights();
        usleep(CYCLE_TIME * 1000);
        current_cycle++;
        if (current_cycle == PEDESTRIAN_INTERVAL) {
            current_cycle = 0;
            current_pedestrian_cycle++;
            if (current_pedestrian_cycle == 2) {
                current_pedestrian_cycle = 0;
            }
        }
    }
    return 0;
}