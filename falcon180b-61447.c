//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

int main() {
    srand(time(NULL));
    int x = rand() % 1000;
    int y = rand() % 1000;
    int heading = rand() % 360;
    int speed = 5;
    int turnSpeed = 5;

    while (1) {
        printf("Current position: (%d, %d)\n", x, y);
        printf("Heading: %d degrees\n", heading);
        printf("Speed: %d units/second\n", speed);
        printf("Turn speed: %d degrees/second\n\n", turnSpeed);

        int moveForward = rand() % 2;
        int turnLeft = rand() % 2;
        int turnRight = rand() % 2;

        if (moveForward) {
            x += cos(heading * PI / 180) * speed;
            y += sin(heading * PI / 180) * speed;
        }

        if (turnLeft) {
            heading -= turnSpeed;
            if (heading < 0) {
                heading += 360;
            }
        }

        if (turnRight) {
            heading += turnSpeed;
            if (heading >= 360) {
                heading -= 360;
            }
        }

        printf("Next position: (%d, %d)\n", x, y);
        printf("Next heading: %d degrees\n\n", heading);

        usleep(500000);
    }

    return 0;
}