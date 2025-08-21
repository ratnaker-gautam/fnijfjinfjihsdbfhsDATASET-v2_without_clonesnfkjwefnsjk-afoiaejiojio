//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 50
#define MIN_SPEED 1
#define ACCELERATION_RATE 5
#define BRAKING_RATE 2

void move_vehicle(int speed, int direction) {
    printf("Vehicle is moving at %d km/h in %s direction.\n", speed, direction == 1? "forward" : "reverse");
}

void turn_vehicle(int direction) {
    printf("Vehicle is turning %s.\n", direction == 1? "left" : "right");
}

void accelerate_vehicle(int speed) {
    if (speed < MAX_SPEED) {
        speed += ACCELERATION_RATE;
        printf("Vehicle is accelerating to %d km/h.\n", speed);
    } else {
        printf("Vehicle has reached maximum speed of %d km/h.\n", MAX_SPEED);
    }
}

void brake_vehicle(int speed) {
    if (speed > MIN_SPEED) {
        speed -= BRAKING_RATE;
        printf("Vehicle is braking to %d km/h.\n", speed);
    } else {
        printf("Vehicle has stopped.\n");
    }
}

int main() {
    int speed = 0;
    int direction = 1; // 1 for forward, -1 for reverse

    srand(time(NULL));

    while (1) {
        int choice = rand() % 4; // 0: move forward, 1: move backward, 2: turn left, 3: turn right

        switch (choice) {
            case 0:
                move_vehicle(speed, direction);
                break;
            case 1:
                move_vehicle(-speed, -direction);
                break;
            case 2:
                turn_vehicle(direction);
                break;
            case 3:
                turn_vehicle(-direction);
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }

        if (speed == 0) {
            if (direction == 1) {
                accelerate_vehicle(speed);
            } else {
                brake_vehicle(speed);
            }
        }

        printf("\n");
    }

    return 0;
}