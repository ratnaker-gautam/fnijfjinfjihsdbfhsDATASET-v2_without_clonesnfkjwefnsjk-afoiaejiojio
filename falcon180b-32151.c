//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 20
#define MAX_DELAY 100
#define MIN_DELAY 20

enum {
    FORWARD = 0,
    BACKWARD = 1,
    LEFT = 2,
    RIGHT = 3
};

struct {
    int speed;
    int turn;
    int delay;
} remote_control = {
   .speed = MAX_SPEED,
   .turn = MAX_TURN,
   .delay = MAX_DELAY
};

void main() {
    // Initialize random seed
    srand(time(NULL));

    // Main loop
    while (1) {
        // Set direction based on remote control input
        int direction = rand() % 4;

        // Set speed based on remote control input
        remote_control.speed = rand() % (MAX_SPEED + 1);

        // Set turn based on remote control input
        remote_control.turn = rand() % (MAX_TURN + 1);

        // Set delay based on remote control input
        remote_control.delay = rand() % (MAX_DELAY - MIN_DELAY + 1) + MIN_DELAY;

        // Move the vehicle
        printf("Vehicle is moving %s with speed %d, turn %d and delay %d\n",
               (direction == FORWARD)? "forward" :
               (direction == BACKWARD)? "backward" :
               (direction == LEFT)? "left" : "right",
               remote_control.speed, remote_control.turn, remote_control.delay);

        // Wait for the specified delay
        usleep(remote_control.delay * 1000);
    }
}