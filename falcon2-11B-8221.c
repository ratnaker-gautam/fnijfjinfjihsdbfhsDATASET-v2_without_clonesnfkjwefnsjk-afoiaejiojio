//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define TURN_SPEED 5

void move_forward(int speed) {
    int i;
    for (i = 0; i < speed; i++) {
        printf("Forward...\n");
        sleep(1);
    }
}

void move_backward(int speed) {
    int i;
    for (i = 0; i < speed; i++) {
        printf("Backward...\n");
        sleep(1);
    }
}

void turn_left(int speed) {
    int i;
    for (i = 0; i < speed; i++) {
        printf("Turning Left...\n");
        sleep(1);
    }
}

void turn_right(int speed) {
    int i;
    for (i = 0; i < speed; i++) {
        printf("Turning Right...\n");
        sleep(1);
    }
}

int main() {
    int speed, turn_speed;
    speed = 5;
    turn_speed = 3;

    printf("Program started.\n");

    printf("Move Forward: ");
    move_forward(speed);

    printf("Move Backward: ");
    move_backward(speed);

    printf("Turn Left: ");
    turn_left(turn_speed);

    printf("Turn Right: ");
    turn_right(turn_speed);

    printf("Program finished.\n");

    return 0;
}