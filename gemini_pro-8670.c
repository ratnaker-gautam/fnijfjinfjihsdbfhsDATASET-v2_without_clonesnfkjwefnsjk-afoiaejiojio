//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Drone states
#define DRONE_STATE_IDLE 0
#define DRONE_STATE_FLYING 1
#define DRONE_STATE_LANDING 2

// Drone commands
#define DRONE_CMD_TAKEOFF 1
#define DRONE_CMD_LAND 2
#define DRONE_CMD_MOVE_FORWARD 3
#define DRONE_CMD_MOVE_BACKWARD 4
#define DRONE_CMD_MOVE_LEFT 5
#define DRONE_CMD_MOVE_RIGHT 6
#define DRONE_CMD_ROTATE_LEFT 7
#define DRONE_CMD_ROTATE_RIGHT 8
#define DRONE_CMD_FLIP 9

// Drone speeds
#define DRONE_SPEED_SLOW 1
#define DRONE_SPEED_MEDIUM 2
#define DRONE_SPEED_FAST 3

// Drone flips
#define DRONE_FLIP_FORWARD 1
#define DRONE_FLIP_BACKWARD 2
#define DRONE_FLIP_LEFT 3
#define DRONE_FLIP_RIGHT 4

// Drone struct
typedef struct {
    int state;
    int speed;
    int altitude;
    int pitch;
    int roll;
    int yaw;
} drone_t;

// Drone functions
void drone_init(drone_t *drone) {
    drone->state = DRONE_STATE_IDLE;
    drone->speed = DRONE_SPEED_SLOW;
    drone->altitude = 0;
    drone->pitch = 0;
    drone->roll = 0;
    drone->yaw = 0;
}

void drone_takeoff(drone_t *drone) {
    if (drone->state == DRONE_STATE_IDLE) {
        drone->state = DRONE_STATE_FLYING;
        printf("Drone taking off...\n");
    } else {
        printf("Drone is already flying.\n");
    }
}

void drone_land(drone_t *drone) {
    if (drone->state == DRONE_STATE_FLYING) {
        drone->state = DRONE_STATE_LANDING;
        printf("Drone landing...\n");
    } else {
        printf("Drone is already landed.\n");
    }
}

void drone_move_forward(drone_t *drone) {
    if (drone->state == DRONE_STATE_FLYING) {
        drone->pitch = -1;
        printf("Drone moving forward...\n");
    } else {
        printf("Drone is not flying.\n");
    }
}

void drone_move_backward(drone_t *drone) {
    if (drone->state == DRONE_STATE_FLYING) {
        drone->pitch = 1;
        printf("Drone moving backward...\n");
    } else {
        printf("Drone is not flying.\n");
    }
}

void drone_move_left(drone_t *drone) {
    if (drone->state == DRONE_STATE_FLYING) {
        drone->roll = -1;
        printf("Drone moving left...\n");
    } else {
        printf("Drone is not flying.\n");
    }
}

void drone_move_right(drone_t *drone) {
    if (drone->state == DRONE_STATE_FLYING) {
        drone->roll = 1;
        printf("Drone moving right...\n");
    } else {
        printf("Drone is not flying.\n");
    }
}

void drone_rotate_left(drone_t *drone) {
    if (drone->state == DRONE_STATE_FLYING) {
        drone->yaw = -1;
        printf("Drone rotating left...\n");
    } else {
        printf("Drone is not flying.\n");
    }
}

void drone_rotate_right(drone_t *drone) {
    if (drone->state == DRONE_STATE_FLYING) {
        drone->yaw = 1;
        printf("Drone rotating right...\n");
    } else {
        printf("Drone is not flying.\n");
    }
}

void drone_flip(drone_t *drone, int direction) {
    if (drone->state == DRONE_STATE_FLYING) {
        switch (direction) {
            case DRONE_FLIP_FORWARD:
                drone->pitch = -2;
                printf("Drone flipping forward...\n");
                break;
            case DRONE_FLIP_BACKWARD:
                drone->pitch = 2;
                printf("Drone flipping backward...\n");
                break;
            case DRONE_FLIP_LEFT:
                drone->roll = -2;
                printf("Drone flipping left...\n");
                break;
            case DRONE_FLIP_RIGHT:
                drone->roll = 2;
                printf("Drone flipping right...\n");
                break;
        }
    } else {
        printf("Drone is not flying.\n");
    }
}

// Main function
int main() {
    // Create a drone
    drone_t drone;

    // Initialize the drone
    drone_init(&drone);

    // Take off the drone
    drone_takeoff(&drone);

    // Move the drone forward
    drone_move_forward(&drone);

    // Rotate the drone left
    drone_rotate_left(&drone);

    // Flip the drone forward
    drone_flip(&drone, DRONE_FLIP_FORWARD);

    // Land the drone
    drone_land(&drone);

    return 0;
}