//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 50 // maximum speed of the vehicle
#define MAX_TURN 30 // maximum turning angle of the vehicle
#define MOVE_DISTANCE 5 // distance moved by the vehicle in one iteration
#define TURN_DISTANCE 10 // distance turned by the vehicle in one iteration
#define DELAY 50 // delay between each iteration (in milliseconds)

void move(int speed, int turn);
void turn(int turn);

int main() {
    int speed = 0;
    int turn = 0;

    srand(time(NULL));

    printf("Remote Control Vehicle Simulation\n");
    printf("Use the arrow keys to control the vehicle.\n");
    printf("Press 'q' to quit.\n");

    while(1) {
        printf("Speed: %d\n", speed);
        printf("Turn: %d\n", turn);

        move(speed, turn);

        char input = getchar();

        if(input == 'q' || input == 'Q') {
            break;
        }

        if(input == 'w' || input == 'W') {
            speed += 5;
        } else if(input =='s' || input == 'S') {
            speed -= 5;
        }

        if(input == 'a' || input == 'A') {
            turn += 5;
        } else if(input == 'd' || input == 'D') {
            turn -= 5;
        }

        if(speed < 0) {
            speed = 0;
        } else if(speed > MAX_SPEED) {
            speed = MAX_SPEED;
        }

        if(turn < 0) {
            turn = 0;
        } else if(turn > MAX_TURN) {
            turn = MAX_TURN;
        }
    }

    return 0;
}

void move(int speed, int turn) {
    int moveDistance = MOVE_DISTANCE * speed / MAX_SPEED;
    int turnDistance = TURN_DISTANCE * turn / MAX_TURN;

    for(int i = 0; i < moveDistance; i++) {
        printf(".");
        usleep(DELAY * 1000);
    }

    printf("\n");

    for(int i = 0; i < turnDistance; i++) {
        printf(".");
        usleep(DELAY * 1000);
    }
}

void turn(int turn) {
    int turnDistance = TURN_DISTANCE * turn / MAX_TURN;

    for(int i = 0; i < turnDistance; i++) {
        printf(".");
        usleep(DELAY * 1000);
    }
}