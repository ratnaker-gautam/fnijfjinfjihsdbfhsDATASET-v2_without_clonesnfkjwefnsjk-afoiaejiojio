//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Define robot coordinates
#define X_MIN -100
#define X_MAX 100
#define Y_MIN -100
#define Y_MAX 100

// Define movement speed
#define SPEED 10

// Define movement directions
#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

void move(int direction, int speed) {
    printf("The robot moves %d in the %d direction.\n", speed, direction);
}

int main() {
    srand(time(NULL));

    // Initialize robot position
    int x = rand() % (X_MAX - X_MIN + 1) + X_MIN;
    int y = rand() % (Y_MAX - Y_MIN + 1) + Y_MIN;

    printf("The robot starts at position (%d, %d).\n", x, y);

    // Move the robot randomly
    int direction;
    while (1) {
        direction = rand() % 4;
        move(direction, SPEED);
        int newX = x + (direction == UP? 0 : direction == DOWN? 0 : SPEED);
        int newY = y + (direction == LEFT? 0 : direction == RIGHT? 0 : SPEED);

        if (newX >= X_MIN && newX <= X_MAX && newY >= Y_MIN && newY <= Y_MAX) {
            x = newX;
            y = newY;
        } else {
            printf("The robot hits a wall and stops at position (%d, %d).\n", x, y);
            break;
        }
    }

    return 0;
}