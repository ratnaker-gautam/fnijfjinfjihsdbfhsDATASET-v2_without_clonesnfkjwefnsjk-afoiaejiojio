//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DELAY 100000 //10 times a second

void moveForward(int speed);
void turnLeft(int speed);
void turnRight(int speed);
void stop();

int main() {
    int speed = 5;
    int leftSpeed = 5;
    int rightSpeed = 5;
    int direction = 1;

    srand(time(NULL));

    while (1) {
        if (direction == 1) {
            moveForward(speed);
        } else if (direction == 2) {
            turnLeft(leftSpeed);
        } else if (direction == 3) {
            turnRight(rightSpeed);
        } else if (direction == 4) {
            stop();
        }

        direction = rand() % 4; //change direction randomly

        usleep(DELAY);
    }

    return 0;
}

void moveForward(int speed) {
    printf("Moving forward with speed %d\n", speed);
}

void turnLeft(int speed) {
    printf("Turning left with speed %d\n", speed);
}

void turnRight(int speed) {
    printf("Turning right with speed %d\n", speed);
}

void stop() {
    printf("Stopping\n");
}