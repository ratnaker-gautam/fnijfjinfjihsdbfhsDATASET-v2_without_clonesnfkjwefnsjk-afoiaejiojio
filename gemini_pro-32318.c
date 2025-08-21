//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Control commands
enum {
    TAKEOFF = 1,
    LAND = 2,
    FORWARD = 3,
    BACKWARD = 4,
    LEFT = 5,
    RIGHT = 6,
    UP = 7,
    DOWN = 8,
    FLIP = 9,
    ROTATE = 10,
    EMERGENCY_LAND = 11,
};

// Drone states
enum {
    IDLE = 0,
    TAKING_OFF = 1,
    FLYING = 2,
    LANDING = 3,
    CRASHED = 4,
};

// Drone struct
typedef struct {
    int state;
    int altitude;
    int speed;
    int heading;
} Drone;

// Function to initialize the drone
void init_drone(Drone *drone) {
    drone->state = IDLE;
    drone->altitude = 0;
    drone->speed = 0;
    drone->heading = 0;
}

// Function to take off the drone
void takeoff(Drone *drone) {
    if (drone->state != IDLE) {
        printf("Error: Cannot take off, drone is not in idle state.\n");
        return;
    }

    drone->state = TAKING_OFF;
    printf("Taking off...\n");

    // Simulate takeoff
    sleep(3);

    drone->state = FLYING;
    printf("Drone is now flying.\n");
}

// Function to land the drone
void land(Drone *drone) {
    if (drone->state != FLYING) {
        printf("Error: Cannot land, drone is not in flying state.\n");
        return;
    }

    drone->state = LANDING;
    printf("Landing...\n");

    // Simulate landing
    sleep(3);

    drone->state = IDLE;
    printf("Drone has landed.\n");
}

// Function to move the drone forward
void forward(Drone *drone, int speed) {
    if (drone->state != FLYING) {
        printf("Error: Cannot move forward, drone is not in flying state.\n");
        return;
    }

    drone->speed = speed;
    drone->heading = 0;
    printf("Moving forward at speed %d.\n", speed);
}

// Function to move the drone backward
void backward(Drone *drone, int speed) {
    if (drone->state != FLYING) {
        printf("Error: Cannot move backward, drone is not in flying state.\n");
        return;
    }

    drone->speed = speed;
    drone->heading = 180;
    printf("Moving backward at speed %d.\n", speed);
}

// Function to move the drone left
void left(Drone *drone, int speed) {
    if (drone->state != FLYING) {
        printf("Error: Cannot move left, drone is not in flying state.\n");
        return;
    }

    drone->speed = speed;
    drone->heading = 90;
    printf("Moving left at speed %d.\n", speed);
}

// Function to move the drone right
void right(Drone *drone, int speed) {
    if (drone->state != FLYING) {
        printf("Error: Cannot move right, drone is not in flying state.\n");
        return;
    }

    drone->speed = speed;
    drone->heading = 270;
    printf("Moving right at speed %d.\n", speed);
}

// Function to move the drone up
void up(Drone *drone, int speed) {
    if (drone->state != FLYING) {
        printf("Error: Cannot move up, drone is not in flying state.\n");
        return;
    }

    drone->altitude += speed;
    printf("Moving up at speed %d.\n", speed);
}

// Function to move the drone down
void down(Drone *drone, int speed) {
    if (drone->state != FLYING) {
        printf("Error: Cannot move down, drone is not in flying state.\n");
        return;
    }

    drone->altitude -= speed;
    printf("Moving down at speed %d.\n", speed);
}

// Function to flip the drone
void flip(Drone *drone) {
    if (drone->state != FLYING) {
        printf("Error: Cannot flip, drone is not in flying state.\n");
        return;
    }

    printf("Flipping...\n");

    // Simulate flip
    sleep(2);

    printf("Flip complete.\n");
}

// Function to rotate the drone
void rotate(Drone *drone, int angle) {
    if (drone->state != FLYING) {
        printf("Error: Cannot rotate, drone is not in flying state.\n");
        return;
    }

    drone->heading += angle;
    if (drone->heading >= 360) {
        drone->heading -= 360;
    } else if (drone->heading < 0) {
        drone->heading += 360;
    }

    printf("Rotating to heading %d.\n", drone->heading);
}

// Function to perform an emergency landing
void emergency_land(Drone *drone) {
    printf("Emergency landing...\n");

    // Simulate emergency landing
    sleep(2);

    drone->state = CRASHED;
    printf("Drone has crashed.\n");
}

// Function to print the drone's state
void print_drone_state(Drone *drone) {
    printf("Drone state: ");
    switch (drone->state) {
        case IDLE:
            printf("Idle\n");
            break;
        case TAKING_OFF:
            printf("Taking off\n");
            break;
        case FLYING:
            printf("Flying\n");
            break;
        case LANDING:
            printf("Landing\n");
            break;
        case CRASHED:
            printf("Crashed\n");
            break;
    }
}

// Main function
int main() {
    // Create a drone
    Drone drone;

    // Initialize the drone
    init_drone(&drone);

    // Print the drone's initial state
    print_drone_state(&drone);

    // Take off the drone
    takeoff(&drone);

    // Move the drone forward
    forward(&drone, 5);

    // Move the drone up
    up(&drone, 3);

    // Rotate the drone
    rotate(&drone, 90);

    // Move the drone backward
    backward(&drone, 5);

    // Move the drone down
    down(&drone, 3);

    // Flip the drone
    flip(&drone);

    // Land the drone
    land(&drone);

    // Print the drone's final state
    print_drone_state(&drone);

    return 0;
}