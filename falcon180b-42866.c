//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 10
#define TURN_RADIUS 10

int main() {
    int speed = MIN_SPEED;
    int direction = 1; // 1 for forward, -1 for backward
    int turn = 0; // 1 for left, -1 for right

    srand(time(NULL));

    while(1) {
        // Move forward or backward
        if(speed >= MAX_SPEED) {
            speed = MAX_SPEED;
        } else if(speed <= MIN_SPEED) {
            speed = MIN_SPEED;
        }
        if(direction == 1) {
            printf("Moving forward at speed %d\n", speed);
        } else {
            printf("Moving backward at speed %d\n", speed);
        }

        // Turn left or right
        if(turn >= TURN_RADIUS) {
            turn = TURN_RADIUS;
        } else if(turn <= -TURN_RADIUS) {
            turn = -TURN_RADIUS;
        }
        if(turn > 0) {
            printf("Turning left at radius %d\n", turn);
        } else {
            printf("Turning right at radius %d\n", turn);
        }

        // Change speed, direction, and turn randomly
        if(rand() % 2 == 0) {
            speed += rand() % 10 - 5;
        } else {
            speed -= rand() % 10 - 5;
        }
        if(speed < MIN_SPEED) {
            speed = MIN_SPEED;
        }
        if(speed > MAX_SPEED) {
            speed = MAX_SPEED;
        }
        if(rand() % 2 == 0) {
            direction = 1;
        } else {
            direction = -1;
        }
        if(rand() % 2 == 0) {
            turn += rand() % 10 - 5;
        } else {
            turn -= rand() % 10 - 5;
        }
        if(turn < -TURN_RADIUS) {
            turn = -TURN_RADIUS;
        }
        if(turn > TURN_RADIUS) {
            turn = TURN_RADIUS;
        }

        // Pause for a random amount of time
        int pause = rand() % 5 + 1;
        printf("Pausing for %d seconds...\n", pause);
        for(int i=0; i<pause; i++) {
            printf(".");
            fflush(stdout);
            usleep(100000);
        }
        printf("\n");
    }

    return 0;
}