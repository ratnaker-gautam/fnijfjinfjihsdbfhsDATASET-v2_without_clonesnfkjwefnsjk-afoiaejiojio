//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 100
#define MAX_TURN 100
#define MAX_ACCELERATION 10

int main() {
    int speed = 0;
    int turn = 0;
    int acceleration = 0;

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Use the following keys to control your vehicle:\n");
    printf("W - Accelerate\n");
    printf("S - Decelerate\n");
    printf("A - Turn Left\n");
    printf("D - Turn Right\n");
    printf("Q - Quit\n");

    while (1) {
        char input = getchar();

        if (input == 'w' || input == 'W') {
            if (acceleration < MAX_ACCELERATION) {
                acceleration++;
            }
        } else if (input =='s' || input == 'S') {
            if (acceleration > 0) {
                acceleration--;
            }
        } else if (input == 'a' || input == 'A') {
            if (turn < MAX_TURN) {
                turn++;
            }
        } else if (input == 'd' || input == 'D') {
            if (turn > 0) {
                turn--;
            }
        } else if (input == 'q' || input == 'Q') {
            break;
        }

        if (acceleration > 0) {
            speed += acceleration;
        } else if (acceleration < 0) {
            speed -= acceleration;
        }

        if (speed > MAX_SPEED) {
            speed = MAX_SPEED;
        } else if (speed < 0) {
            speed = 0;
        }

        if (turn > 0) {
            printf("Turning right...\n");
        } else if (turn < 0) {
            printf("Turning left...\n");
        } else {
            printf("Moving forward...\n");
        }

        printf("Current speed: %d\n", speed);
        printf("Current turn: %d\n\n", turn);
    }

    return 0;
}