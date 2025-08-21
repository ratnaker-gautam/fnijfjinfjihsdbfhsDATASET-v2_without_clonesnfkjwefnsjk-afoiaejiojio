//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_TURN 45
#define MIN_TURN -45

#define FORWARD 0
#define BACKWARD 1
#define LEFT 2
#define RIGHT 3
#define STOP 4

int main() {
    int speed = 0;
    int turn = 0;
    char command;

    printf("Remote Control Vehicle Simulation\n");
    printf("Commands: w - forward, s - backward, a - left, d - right, q - stop\n");

    while (1) {
        command = getchar();

        switch (command) {
            case 'w':
            case 'W':
                speed = MAX_SPEED;
                turn = 0;
                break;
            case's':
            case 'S':
                speed = -MAX_SPEED;
                turn = 0;
                break;
            case 'a':
            case 'A':
                speed = 0;
                turn = MAX_TURN;
                break;
            case 'd':
            case 'D':
                speed = 0;
                turn = -MAX_TURN;
                break;
            case 'q':
            case 'Q':
                speed = 0;
                turn = 0;
                break;
            default:
                printf("Invalid command\n");
        }
    }

    return 0;
}