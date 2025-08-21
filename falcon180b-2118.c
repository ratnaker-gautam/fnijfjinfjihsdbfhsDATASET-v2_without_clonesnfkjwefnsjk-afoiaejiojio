//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_SPEED 100
#define MIN_SPEED 1
#define ACCELERATION 5
#define DECELERATION 3

typedef struct {
    int x;
    int y;
} Position;

Position carPosition;
int carSpeed;
bool carMoving;

void init() {
    carPosition.x = 0;
    carPosition.y = 0;
    carSpeed = 0;
    carMoving = false;
    printf("Remote control vehicle simulation started.\n");
}

void moveCar(int direction) {
    if (direction == 1) { // Forward
        carSpeed += ACCELERATION;
        if (carSpeed > MAX_SPEED) {
            carSpeed = MAX_SPEED;
        }
    } else if (direction == -1) { // Backward
        carSpeed -= DECELERATION;
        if (carSpeed < MIN_SPEED) {
            carSpeed = MIN_SPEED;
        }
    } else { // Stop
        carSpeed = 0;
    }
    carMoving = true;
}

void stopCar() {
    carSpeed = 0;
    carMoving = false;
}

void turnCar(int direction) {
    if (direction == 1) { // Right
        carPosition.x += carSpeed;
        carPosition.y -= carSpeed;
    } else if (direction == -1) { // Left
        carPosition.x -= carSpeed;
        carPosition.y += carSpeed;
    }
}

void printCarPosition() {
    printf("Car position: (%d, %d)\n", carPosition.x, carPosition.y);
}

int main() {
    srand(time(NULL));
    init();

    while (true) {
        int direction = rand() % 3 - 1;
        moveCar(direction);
        int turnDirection = rand() % 2 - 1;
        turnCar(turnDirection);

        if (carSpeed == 0) {
            break;
        }

        printf("Car is moving forward.\n");
        usleep(100000);
    }

    stopCar();
    printf("Car stopped.\n");

    return 0;
}