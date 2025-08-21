//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SPEED 10  // Speed of the drone, in meters per second
#define MAX_DISTANCE 100  // Maximum distance the drone can travel, in meters
#define MAX_HEIGHT 50  // Maximum height the drone can reach, in meters
#define MAX_TILT 30  // Maximum tilt angle of the drone, in degrees

typedef struct {
    int x;  // X-coordinate of the drone, in meters
    int y;  // Y-coordinate of the drone, in meters
    int z;  // Z-coordinate of the drone, in meters
    int pitch;  // Pitch angle of the drone, in degrees
    int roll;  // Roll angle of the drone, in degrees
    int yaw;  // Yaw angle of the drone, in degrees
} Drone;

// Function to initialize the drone
void init_drone(Drone *drone) {
    drone->x = 0;
    drone->y = 0;
    drone->z = 0;
    drone->pitch = 0;
    drone->roll = 0;
    drone->yaw = 0;
}

// Function to move the drone forward
void move_forward(Drone *drone, int distance) {
    if (distance <= 0) {
        return;
    }
    if (drone->x + distance > MAX_DISTANCE) {
        distance = MAX_DISTANCE - drone->x;
    }
    drone->x += distance;
}

// Function to move the drone backward
void move_backward(Drone *drone, int distance) {
    if (distance <= 0) {
        return;
    }
    if (drone->x - distance < 0) {
        distance = drone->x;
    }
    drone->x -= distance;
}

// Function to move the drone left
void move_left(Drone *drone, int distance) {
    if (distance <= 0) {
        return;
    }
    if (drone->y - distance < 0) {
        distance = drone->y;
    }
    drone->y -= distance;
}

// Function to move the drone right
void move_right(Drone *drone, int distance) {
    if (distance <= 0) {
        return;
    }
    if (drone->y + distance > MAX_DISTANCE) {
        distance = MAX_DISTANCE - drone->y;
    }
    drone->y += distance;
}

// Function to move the drone up
void move_up(Drone *drone, int distance) {
    if (distance <= 0) {
        return;
    }
    if (drone->z + distance > MAX_HEIGHT) {
        distance = MAX_HEIGHT - drone->z;
    }
    drone->z += distance;
}

// Function to move the drone down
void move_down(Drone *drone, int distance) {
    if (distance <= 0) {
        return;
    }
    if (drone->z - distance < 0) {
        distance = drone->z;
    }
    drone->z -= distance;
}

// Function to pitch the drone up
void pitch_up(Drone *drone, int angle) {
    if (angle <= 0) {
        return;
    }
    if (drone->pitch + angle > MAX_TILT) {
        angle = MAX_TILT - drone->pitch;
    }
    drone->pitch += angle;
}

// Function to pitch the drone down
void pitch_down(Drone *drone, int angle) {
    if (angle <= 0) {
        return;
    }
    if (drone->pitch - angle < -MAX_TILT) {
        angle = drone->pitch + MAX_TILT;
    }
    drone->pitch -= angle;
}

// Function to roll the drone left
void roll_left(Drone *drone, int angle) {
    if (angle <= 0) {
        return;
    }
    if (drone->roll - angle < -MAX_TILT) {
        angle = drone->roll + MAX_TILT;
    }
    drone->roll -= angle;
}

// Function to roll the drone right
void roll_right(Drone *drone, int angle) {
    if (angle <= 0) {
        return;
    }
    if (drone->roll + angle > MAX_TILT) {
        angle = MAX_TILT - drone->roll;
    }
    drone->roll += angle;
}

// Function to yaw the drone left
void yaw_left(Drone *drone, int angle) {
    if (angle <= 0) {
        return;
    }
    drone->yaw -= angle;
}

// Function to yaw the drone right
void yaw_right(Drone *drone, int angle) {
    if (angle <= 0) {
        return;
    }
    drone->yaw += angle;
}

// Function to print the current state of the drone
void print_drone_state(Drone *drone) {
    printf("X: %d, Y: %d, Z: %d\n", drone->x, drone->y, drone->z);
    printf("Pitch: %d, Roll: %d, Yaw: %d\n", drone->pitch, drone->roll, drone->yaw);
}

int main() {
    Drone drone;

    // Initialize the drone
    init_drone(&drone);

    // Cue to lift a heart
    pitch_up(&drone, 10);
    move_forward(&drone, 10);
    roll_left(&drone, 10);
    move_forward(&drone, 10);
    roll_right(&drone, 10);
    move_forward(&drone, 10);
    
    // Heart's shape is taking form
    pitch_down(&drone, 10);
    move_forward(&drone, 10);
    roll_left(&drone, 10);
    move_forward(&drone, 10);
    roll_right(&drone, 10);
    move_forward(&drone, 10);

    // Final touches to make the heart bloom
    pitch_up(&drone, 10);
    move_right(&drone, 10);
    roll_left(&drone, 10);
    move_forward(&drone, 10);
    roll_right(&drone, 10);
    move_forward(&drone, 10);
    
    // Let the drone hover mid-air
    move_up(&drone, 10);
    yaw_left(&drone, 10);

    // Print the final state of the drone
    print_drone_state(&drone);

    return 0;
}