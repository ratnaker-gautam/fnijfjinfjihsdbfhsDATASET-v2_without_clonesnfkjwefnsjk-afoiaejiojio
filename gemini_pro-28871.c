//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100
#define MAX_STEPS 1000

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create the robot
    struct robot {
        int x;
        int y;
        int direction;
    } robot;

    // Initialize the robot's position and direction
    robot.x = MAX_X / 2;
    robot.y = MAX_Y / 2;
    robot.direction = rand() % 4;

    // Move the robot
    for (int i = 0; i < MAX_STEPS; i++) {
        // Choose a random direction to move in
        int new_direction = rand() % 4;

        // If the new direction is different from the robot's current direction, turn the robot
        if (new_direction != robot.direction) {
            robot.direction = new_direction;
        }

        // Move the robot one step in the chosen direction
        switch (robot.direction) {
            case 0:  // North
                robot.y--;
                break;
            case 1:  // East
                robot.x++;
                break;
            case 2:  // South
                robot.y++;
                break;
            case 3:  // West
                robot.x--;
                break;
        }

        // If the robot has moved outside of the arena, wrap it around to the other side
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

        // Print the robot's position
        printf("Robot position: (%d, %d)\n", robot.x, robot.y);
    }

    return 0;
}