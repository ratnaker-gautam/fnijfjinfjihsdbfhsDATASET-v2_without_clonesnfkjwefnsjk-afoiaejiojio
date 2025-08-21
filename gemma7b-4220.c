//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Define traffic light timing parameters
#define RED_TIME 5
#define YELLOW_TIME 2
#define GREEN_TIME 10

// Define traffic light status
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define direction of traffic flow
#define EAST 0
#define WEST 1
#define SOUTH 2
#define NORTH 3

// Define intersection status
#define EMPTY 0
#define BUSY 1
#define PEDESTRIAN 2

// Global variables
int traffic_light_status = RED;
int direction = EAST;
int intersection_status = EMPTY;

void simulate_traffic_flow() {
    // Traffic light timing
    switch (traffic_light_status) {
        case RED:
            printf("Traffic light is red.\n");
            sleep(RED_TIME);
            traffic_light_status = YELLOW;
            break;
        case YELLOW:
            printf("Traffic light is yellow.\n");
            sleep(YELLOW_TIME);
            traffic_light_status = GREEN;
            break;
        case GREEN:
            printf("Traffic light is green.\n");
            sleep(GREEN_TIME);
            traffic_light_status = RED;
            break;
    }

    // Direction of traffic flow
    switch (direction) {
        case EAST:
            printf("Traffic flowing east.\n");
            intersection_status = BUSY;
            sleep(2);
            intersection_status = EMPTY;
            direction = WEST;
            break;
        case WEST:
            printf("Traffic flowing west.\n");
            intersection_status = BUSY;
            sleep(2);
            intersection_status = EMPTY;
            direction = EAST;
            break;
        case SOUTH:
            printf("Traffic flowing south.\n");
            intersection_status = BUSY;
            sleep(2);
            intersection_status = EMPTY;
            direction = NORTH;
            break;
        case NORTH:
            printf("Traffic flowing north.\n");
            intersection_status = BUSY;
            sleep(2);
            intersection_status = EMPTY;
            direction = SOUTH;
            break;
    }
}

int main() {
    while (1) {
        simulate_traffic_flow();
    }
    return 0;
}