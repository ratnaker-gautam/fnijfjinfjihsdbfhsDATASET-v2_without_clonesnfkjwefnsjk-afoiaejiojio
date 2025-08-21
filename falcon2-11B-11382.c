//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL)); // Seed the random number generator

    int x = 0, y = 0, turn = 0; // Define the variables for the robot's position and turn

    int x_change = 0, y_change = 0; // Define the variables for the changes in the robot's position

    int dx, dy; // Define the variables for the robot's movement direction

    while (1) {
        // Randomly generate the movement direction
        dx = rand() % 3 - 1;
        dy = rand() % 3 - 1;

        printf("Moving %d steps forward\n", rand() % 5 + 1);

        // Update the robot's position based on the movement direction
        if (dx == 0) {
            x += rand() % 2;
        } else if (dx == 1) {
            x -= rand() % 2;
        } else {
            x += rand() % 2;
        }

        if (dy == 0) {
            y += rand() % 2;
        } else if (dy == 1) {
            y -= rand() % 2;
        } else {
            y += rand() % 2;
        }

        // Update the robot's turn based on the movement direction
        if (dx == 0 && dy == 1) {
            turn = (turn + 1) % 4;
        } else if (dx == 1 && dy == 0) {
            turn = (turn + 3) % 4;
        } else if (dx == 0 && dy == -1) {
            turn = (turn + 2) % 4;
        } else if (dx == -1 && dy == 0) {
            turn = (turn + 1) % 4;
        }

        // Update the robot's change in position based on the movement direction
        if (dx == 0 && dy == 1) {
            x_change = 0;
        } else if (dx == 1 && dy == 0) {
            x_change = 1;
        } else if (dx == 0 && dy == -1) {
            x_change = -1;
        } else if (dx == -1 && dy == 0) {
            x_change = 0;
        }

        if (dx == 0 && dy == 1) {
            y_change = 0;
        } else if (dx == 1 && dy == 0) {
            y_change = 1;
        } else if (dx == 0 && dy == -1) {
            y_change = -1;
        } else if (dx == -1 && dy == 0) {
            y_change = 0;
        }

        // Update the robot's position based on the change in position
        if (x_change == 0) {
            x += y_change;
        } else if (x_change == 1) {
            x -= y_change;
        } else if (x_change == -1) {
            x += y_change;
        } else {
            x -= y_change;
        }

        // Update the robot's turn based on the change in position
        if (x_change == 0 && y_change == 1) {
            turn = (turn + 1) % 4;
        } else if (x_change == 1 && y_change == 0) {
            turn = (turn + 3) % 4;
        } else if (x_change == 0 && y_change == -1) {
            turn = (turn + 2) % 4;
        } else if (x_change == -1 && y_change == 0) {
            turn = (turn + 1) % 4;
        }

        // Print the robot's position and turn
        printf("Robot's position: (%d, %d)\n", x, y);
        printf("Robot's turn: %d\n", turn);

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}