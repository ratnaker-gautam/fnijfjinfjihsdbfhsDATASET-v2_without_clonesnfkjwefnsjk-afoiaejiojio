//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the remote control vehicle's speed and direction
#define SPEED 10
#define FORWARD 1
#define BACKWARD -1
#define LEFT -1
#define RIGHT 1

// Define the remote control vehicle's position and orientation
int x = 0;
int y = 0;
int direction = FORWARD;

// Define the remote control vehicle's movement functions
void move(int dx, int dy) {
    x += dx * SPEED;
    y += dy * SPEED;
}

void turn(int angle) {
    int new_direction = (direction + angle + 4) % 4;
    if (new_direction!= direction) {
        direction = new_direction;
        printf("Vehicle turned %d degrees.\n", angle);
    }
}

// Define the remote control vehicle's main loop
int main() {
    srand(time(0));

    while (1) {
        // Move the remote control vehicle forward
        move(0, 0);

        // Turn the remote control vehicle randomly
        int turn_angle = rand() % 360;
        turn(turn_angle);

        // Print the remote control vehicle's current position and orientation
        printf("Vehicle is at (%d, %d) facing %d degrees.\n", x, y, direction * 90);

        // Pause for a short amount of time
        usleep(100000);
    }

    return 0;
}