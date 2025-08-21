//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: minimalist
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define DRONE_SPEED 10  // cm/s
#define DRONE_TURN_RADIUS 50  // cm

typedef struct {
    int x;
    int y;
    int theta;  // degrees
} drone_state;

drone_state drone;

void move_forward(int distance) {
    drone.x += distance * cos(drone.theta * M_PI / 180);
    drone.y += distance * sin(drone.theta * M_PI / 180);
}

void turn_left(int angle) {
    drone.theta += angle;
    drone.theta = fmod(drone.theta + 360, 360);
}

void turn_right(int angle) {
    drone.theta -= angle;
    drone.theta = fmod(drone.theta + 360, 360);
}

void print_state() {
    printf("Drone state: x = %d, y = %d, theta = %d\n", drone.x, drone.y, drone.theta);
}

int main() {
    drone.x = 0;
    drone.y = 0;
    drone.theta = 0;

    printf("Initial drone state:\n");
    print_state();

    printf("\nSending commands to the drone:\n");
    move_forward(100);
    turn_left(90);
    move_forward(100);
    turn_right(90);
    move_forward(100);
    turn_left(90);
    move_forward(100);
    turn_right(90);

    printf("\nFinal drone state:\n");
    print_state();
}