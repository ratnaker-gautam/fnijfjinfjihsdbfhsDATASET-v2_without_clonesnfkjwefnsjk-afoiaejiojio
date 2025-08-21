//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define ACCELERATION 1
#define DECELERATION 1
#define TURN_RATE 5
#define MOVE_DISTANCE 10
#define TURN_DISTANCE 5
#define SLEEP_TIME 50

void move_forward(int speed) {
    printf("Moving forward at %d km/h\n", speed);
    sleep(SLEEP_TIME);
}

void turn_left(int speed) {
    printf("Turning left at %d km/h\n", speed);
    sleep(SLEEP_TIME);
}

void turn_right(int speed) {
    printf("Turning right at %d km/h\n", speed);
    sleep(SLEEP_TIME);
}

void stop() {
    printf("Stopping\n");
    sleep(SLEEP_TIME);
}

int main() {
    int speed = MIN_SPEED;
    int direction = 1;
    int distance = 0;

    srand(time(NULL));

    while (1) {
        printf("Current speed: %d km/h\n", speed);
        printf("Current direction: %d\n", direction);
        printf("Distance traveled: %d meters\n", distance);

        int choice = rand() % 4;

        switch (choice) {
            case 0:
                printf("Accelerating\n");
                speed += ACCELERATION;
                if (speed > MAX_SPEED) {
                    speed = MAX_SPEED;
                }
                break;
            case 1:
                printf("Decelerating\n");
                speed -= DECELERATION;
                if (speed < MIN_SPEED) {
                    speed = MIN_SPEED;
                }
                break;
            case 2:
                printf("Turning left\n");
                turn_left(speed);
                direction = (direction + 3) % 4;
                break;
            case 3:
                printf("Turning right\n");
                turn_right(speed);
                direction = (direction + 1) % 4;
                break;
        }

        distance += (speed * MOVE_DISTANCE) / MAX_SPEED;

        if (distance >= 100) {
            printf("Reached destination\n");
            break;
        }
    }

    return 0;
}