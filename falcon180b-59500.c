//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define TURN_RATE 5
#define FORWARD_ACCELERATION 1
#define BACKWARD_ACCELERATION -1
#define TURN_ACCELERATION 1
#define STRAIGHT_ACCELERATION 0

int main() {
    srand(time(NULL));

    int speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    int turnRate = rand() % (TURN_RATE - MIN_SPEED + 1) + MIN_SPEED;

    printf("Speed: %d\n", speed);
    printf("Turn Rate: %d\n", turnRate);

    int direction = 1;
    int acceleration = FORWARD_ACCELERATION;

    while (1) {
        printf("Enter command (f for forward, b for backward, t for turn, s for straight, q to quit): ");
        char command = getchar();

        if (command == 'f') {
            acceleration = FORWARD_ACCELERATION;
        } else if (command == 'b') {
            acceleration = BACKWARD_ACCELERATION;
        } else if (command == 't') {
            acceleration = TURN_ACCELERATION;
        } else if (command =='s') {
            acceleration = STRAIGHT_ACCELERATION;
        } else if (command == 'q') {
            break;
        }

        if (acceleration == FORWARD_ACCELERATION) {
            speed += direction * FORWARD_ACCELERATION;
            if (speed > MAX_SPEED) {
                speed = MAX_SPEED;
            }
        } else if (acceleration == BACKWARD_ACCELERATION) {
            speed += direction * BACKWARD_ACCELERATION;
            if (speed < MIN_SPEED) {
                speed = MIN_SPEED;
            }
        } else if (acceleration == TURN_ACCELERATION) {
            turnRate += direction * TURN_RATE;
            if (turnRate > TURN_RATE) {
                turnRate = TURN_RATE;
            } else if (turnRate < MIN_SPEED) {
                turnRate = MIN_SPEED;
            }
        } else if (acceleration == STRAIGHT_ACCELERATION) {
            turnRate = 0;
        }

        printf("Speed: %d\n", speed);
        printf("Turn Rate: %d\n", turnRate);
    }

    return 0;
}