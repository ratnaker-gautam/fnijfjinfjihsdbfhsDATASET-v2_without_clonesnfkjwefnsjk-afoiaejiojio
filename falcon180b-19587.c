//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 0

int main() {
    char direction;
    int speed = 0;

    printf("Welcome to the Remote Control Vehicle Simulator!\n");
    printf("Press 'w' to move forward,'s' to move backward,\n");
    printf("'a' to turn left, 'd' to turn right, and 'q' to quit.\n");

    while (1) {
        direction = getchar();

        switch (direction) {
            case 'w':
                speed += 10;
                if (speed > MAX_SPEED) {
                    speed = MAX_SPEED;
                }
                printf("Vehicle is moving forward at %d km/h.\n", speed);
                break;
            case's':
                speed -= 10;
                if (speed < MIN_SPEED) {
                    speed = MIN_SPEED;
                }
                printf("Vehicle is moving backward at %d km/h.\n", speed);
                break;
            case 'a':
                printf("Vehicle is turning left.\n");
                break;
            case 'd':
                printf("Vehicle is turning right.\n");
                break;
            case 'q':
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid input. Please try again.\n");
        }

        if (speed!= 0) {
            speed -= 5;
        }

        if (speed == 0) {
            printf("Vehicle has stopped.\n");
        }

        usleep(100000);
    }

    return 0;
}