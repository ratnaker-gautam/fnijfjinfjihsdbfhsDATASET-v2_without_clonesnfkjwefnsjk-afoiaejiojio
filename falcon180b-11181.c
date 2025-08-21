//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 0

int main() {
    int speed = MIN_SPEED;
    int direction = 1;

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Use the arrow keys to control the vehicle.\n");
    printf("Press 'q' to quit.\n");

    while (1) {
        system("clear");

        printf("Current speed: %d\n", speed);
        printf("Current direction: %d\n", direction);

        int key = getchar();

        if (key == 'q' || key == 'Q') {
            break;
        }

        if (key == 'w' || key == 'W') {
            speed += 5;
            if (speed > MAX_SPEED) {
                speed = MAX_SPEED;
            }
        } else if (key =='s' || key == 'S') {
            speed -= 5;
            if (speed < MIN_SPEED) {
                speed = MIN_SPEED;
            }
        }

        if (key == 'a' || key == 'A') {
            direction = -1;
        } else if (key == 'd' || key == 'D') {
            direction = 1;
        }

        usleep(100000);
    }

    return 0;
}