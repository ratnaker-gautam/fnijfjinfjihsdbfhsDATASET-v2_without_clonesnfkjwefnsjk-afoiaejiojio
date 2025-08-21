//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the drone's state
typedef enum {
    IDLE,
    FLYING,
    LANDING
} drone_state;

// Define the drone's commands
typedef enum {
    TAKEOFF,
    LAND,
    MOVE_FORWARD,
    MOVE_BACKWARD,
    MOVE_LEFT,
    MOVE_RIGHT,
    ROTATE_LEFT,
    ROTATE_RIGHT,
    FLIP,
    STOP
} drone_command;

// Define the drone's structure
typedef struct {
    drone_state state;
    int altitude;
    int x_position;
    int y_position;
    int heading;
} drone;

// Initialize the drone
void init_drone(drone *d) {
    d->state = IDLE;
    d->altitude = 0;
    d->x_position = 0;
    d->y_position = 0;
    d->heading = 0;
}

// Take off the drone
void takeoff(drone *d) {
    if (d->state == IDLE) {
        d->state = FLYING;
        d->altitude = 1;
        printf("Drone taking off.\n");
    } else {
        printf("Drone is already flying.\n");
    }
}

// Land the drone
void land(drone *d) {
    if (d->state == FLYING) {
        d->state = LANDING;
        d->altitude = 0;
        printf("Drone landing.\n");
    } else {
        printf("Drone is already landed.\n");
    }
}

// Move the drone forward
void move_forward(drone *d) {
    if (d->state == FLYING) {
        d->x_position += 1;
        printf("Drone moving forward.\n");
    } else {
        printf("Drone must be flying to move.\n");
    }
}

// Move the drone backward
void move_backward(drone *d) {
    if (d->state == FLYING) {
        d->x_position -= 1;
        printf("Drone moving backward.\n");
    } else {
        printf("Drone must be flying to move.\n");
    }
}

// Move the drone left
void move_left(drone *d) {
    if (d->state == FLYING) {
        d->y_position -= 1;
        printf("Drone moving left.\n");
    } else {
        printf("Drone must be flying to move.\n");
    }
}

// Move the drone right
void move_right(drone *d) {
    if (d->state == FLYING) {
        d->y_position += 1;
        printf("Drone moving right.\n");
    } else {
        printf("Drone must be flying to move.\n");
    }
}

// Rotate the drone left
void rotate_left(drone *d) {
    if (d->state == FLYING) {
        d->heading -= 1;
        printf("Drone rotating left.\n");
    } else {
        printf("Drone must be flying to rotate.\n");
    }
}

// Rotate the drone right
void rotate_right(drone *d) {
    if (d->state == FLYING) {
        d->heading += 1;
        printf("Drone rotating right.\n");
    } else {
        printf("Drone must be flying to rotate.\n");
    }
}

// Flip the drone
void flip(drone *d) {
    if (d->state == FLYING) {
        printf("Drone flipping.\n");
    } else {
        printf("Drone must be flying to flip.\n");
    }
}

// Stop the drone
void stop(drone *d) {
    if (d->state == FLYING) {
        d->state = IDLE;
        printf("Drone stopping.\n");
    } else {
        printf("Drone is already stopped.\n");
    }
}

// Print the drone's state
void print_drone_state(drone *d) {
    printf("Drone state: %s\n", d->state == IDLE ? "IDLE" : d->state == FLYING ? "FLYING" : "LANDING");
    printf("Drone altitude: %d\n", d->altitude);
    printf("Drone x-position: %d\n", d->x_position);
    printf("Drone y-position: %d\n", d->y_position);
    printf("Drone heading: %d\n", d->heading);
}

// Main function
int main() {
    // Initialize the drone
    drone d;
    init_drone(&d);

    // Print the drone's initial state
    printf("Initial drone state:\n");
    print_drone_state(&d);

    // Take off the drone
    takeoff(&d);

    // Move the drone forward
    move_forward(&d);

    // Rotate the drone left
    rotate_left(&d);

    // Move the drone backward
    move_backward(&d);

    // Move the drone right
    move_right(&d);

    // Rotate the drone right
    rotate_right(&d);

    // Flip the drone
    flip(&d);

    // Land the drone
    land(&d);

    // Print the drone's final state
    printf("Final drone state:\n");
    print_drone_state(&d);

    return 0;
}