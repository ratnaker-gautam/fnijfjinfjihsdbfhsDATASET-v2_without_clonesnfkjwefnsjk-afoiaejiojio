//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: configurable
/* C Robot Movement Control Example

   This program defines a struct `robot` which contains the robot's position.
   Then it creates a function `move_robot` which can be called to move the robot in a
   given direction. Finally, it creates a function `main` which calls `move_robot`
   to move the robot in a square pattern.
*/

#include <stdio.h>
#include <stdlib.h>

/* The position of the robot. */
struct robot {
    int x;
    int y;
};

/* Move the robot in a given direction. */
void move_robot(struct robot *robot, char direction) {
    switch (direction) {
        case 'N':
            robot->y++;
            break;
        case 'S':
            robot->y--;
            break;
        case 'E':
            robot->x++;
            break;
        case 'W':
            robot->x--;
            break;
    }
}

/* Main function. */
int main(void) {
    // Create a robot and initialize its position.
    struct robot robot = {0, 0};

    // Move the robot in a square pattern.
    move_robot(&robot, 'N');
    move_robot(&robot, 'E');
    move_robot(&robot, 'S');
    move_robot(&robot, 'W');

    // Print the robot's final position.
    printf("The robot's final position is (%d, %d).\n", robot.x, robot.y);

    return 0;
}