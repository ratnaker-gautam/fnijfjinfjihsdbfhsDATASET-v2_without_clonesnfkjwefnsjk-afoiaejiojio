//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4
#define STOP 5

volatile int speed = MIN_SPEED;
volatile int direction = STOP;

void forward(int sign) {
    speed += sign * 5;
    if (speed > MAX_SPEED) {
        speed = MAX_SPEED;
    }
}

void backward(int sign) {
    speed -= sign * 5;
    if (speed < MIN_SPEED) {
        speed = MIN_SPEED;
    }
}

void turn_left(int sign) {
    if (direction == FORWARD) {
        forward(sign);
    } else if (direction == BACKWARD) {
        backward(sign);
    }
}

void turn_right(int sign) {
    if (direction == FORWARD) {
        backward(sign);
    } else if (direction == BACKWARD) {
        forward(sign);
    }
}

void stop() {
    speed = MIN_SPEED;
}

void control(int key) {
    switch (key) {
        case FORWARD:
            forward(1);
            direction = FORWARD;
            break;
        case BACKWARD:
            backward(1);
            direction = BACKWARD;
            break;
        case LEFT:
            turn_left(1);
            break;
        case RIGHT:
            turn_right(1);
            break;
        case STOP:
            stop();
            direction = STOP;
            break;
        default:
            break;
    }
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        stop();
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler);

    while (1) {
        int key = getchar();
        control(key);
        usleep(100000);
    }

    return 0;
}