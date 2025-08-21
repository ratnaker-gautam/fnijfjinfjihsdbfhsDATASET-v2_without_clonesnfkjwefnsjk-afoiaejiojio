//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define robot movement functions
void move_forward();
void turn_left();
void turn_right();
void stop();

// Define robot position variables
int x = 0;
int y = 0;
int direction = 0;

// Define robot movement speed
int speed = 10;

// Define robot movement functions
void move_forward() {
    printf("Moving forward...\n");
    x += speed;
}

void turn_left() {
    printf("Turning left...\n");
    direction -= 90;
}

void turn_right() {
    printf("Turning right...\n");
    direction += 90;
}

void stop() {
    printf("Stopping...\n");
}

// Define main program loop
int main() {
    srand(time(NULL));

    // Initialize robot position
    x = rand() % 100;
    y = rand() % 100;

    // Move robot randomly
    while (1) {
        int movement = rand() % 4;

        if (movement == 0) {
            move_forward();
        } else if (movement == 1) {
            turn_left();
        } else if (movement == 2) {
            turn_right();
        } else {
            stop();
        }

        printf("Robot is at position (%d, %d) facing direction %d\n", x, y, direction);
        printf("Press enter to continue...\n");
        getchar();
    }

    return 0;
}