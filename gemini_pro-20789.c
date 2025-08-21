//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100
#define MAX_MOVES 1000

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Create the robot.
    struct robot {
        int x;
        int y;
        int direction;
    } robot = {0, 0, 0};

    // Create the world.
    int world[MAX_X][MAX_Y];
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            world[i][j] = 0;
        }
    }

    // Place the robot in the world.
    world[robot.x][robot.y] = 1;

    // Move the robot.
    for (int i = 0; i < MAX_MOVES; i++) {
        // Get a random direction.
        int direction = rand() % 4;

        // Move the robot in the given direction.
        switch (direction) {
            case 0:
                robot.x++;
                break;
            case 1:
                robot.y++;
                break;
            case 2:
                robot.x--;
                break;
            case 3:
                robot.y--;
                break;
        }

        // Wrap the robot around the world.
        if (robot.x < 0) {
            robot.x = MAX_X - 1;
        } else if (robot.x >= MAX_X) {
            robot.x = 0;
        }

        if (robot.y < 0) {
            robot.y = MAX_Y - 1;
        } else if (robot.y >= MAX_Y) {
            robot.y = 0;
        }

        // Place the robot in the world.
        world[robot.x][robot.y] = 1;
    }

    // Print the world.
    for (int i = 0; i < MAX_X; i++) {
        for (int j = 0; j < MAX_Y; j++) {
            printf("%d ", world[i][j]);
        }
        printf("\n");
    }

    return 0;
}