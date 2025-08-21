//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

// Robot movement control
enum direction {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

struct robot {
    int x;
    int y;
    enum direction dir;
};

// Initialize the robot
void init_robot(struct robot *r) {
    r->x = 0;
    r->y = 0;
    r->dir = NORTH;
}

// Move the robot forward
void move_forward(struct robot *r) {
    switch (r->dir) {
        case NORTH:
            r->y++;
            break;
        case EAST:
            r->x++;
            break;
        case SOUTH:
            r->y--;
            break;
        case WEST:
            r->x--;
            break;
    }
}

// Turn the robot left
void turn_left(struct robot *r) {
    r->dir = (r->dir + 3) % 4;
}

// Turn the robot right
void turn_right(struct robot *r) {
    r->dir = (r->dir + 1) % 4;
}

// Print the robot's position
void print_robot(struct robot *r) {
    printf("Robot position: (%d, %d)\n", r->x, r->y);
}

int main() {
    // Create a robot
    struct robot r;

    // Initialize the robot
    init_robot(&r);

    // Move the robot forward 5 times
    for (int i = 0; i < 5; i++) {
        move_forward(&r);
    }

    // Turn the robot left
    turn_left(&r);

    // Move the robot forward 3 times
    for (int i = 0; i < 3; i++) {
        move_forward(&r);
    }

    // Turn the robot right
    turn_right(&r);

    // Move the robot forward 2 times
    for (int i = 0; i < 2; i++) {
        move_forward(&r);
    }

    // Print the robot's position
    print_robot(&r);

    return 0;
}