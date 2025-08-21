//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define LEFT_TURN_SIGNAL 0
#define RIGHT_TURN_SIGNAL 1
#define STRAIGHT_SIGNAL 2

#define EAST_BOUND 0
#define WEST_BOUND 1

#define NORTH_BOUND 2
#define SOUTH_BOUND 3

#define RED 0
#define YELLOW 1
#define GREEN 2

typedef struct TrafficLight {
    int current_state;
    int next_state;
    int signal_state;
} TrafficLight;

TrafficLight traffic_lights[4] = {
    {RED, YELLOW, LEFT_TURN_SIGNAL},
    {RED, YELLOW, RIGHT_TURN_SIGNAL},
    {RED, YELLOW, STRAIGHT_SIGNAL},
    {RED, YELLOW, STRAIGHT_SIGNAL}
};

void simulate_traffic_flow() {
    time_t t;
    srand(time(NULL));

    for (t = 0; t < 10; t++) {
        // Randomly choose direction
        int direction = rand() % 4;

        // Check if traffic light is green for chosen direction
        if (traffic_lights[direction].signal_state == GREEN) {
            // Vehicle moves forward
            printf("Vehicle moves forward in direction %d\n", direction);
        } else {
            // Vehicle stops
            printf("Vehicle stops at traffic light in direction %d\n", direction);
        }

        // Change traffic light state
        traffic_lights[direction].current_state = traffic_lights[direction].next_state;
    }
}

int main() {
    simulate_traffic_flow();

    return 0;
}