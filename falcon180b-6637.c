//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Define the robot's position and direction
typedef struct {
    int x;
    int y;
    int dir;
} Robot;

//Initialize the robot's position and direction
void initRobot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->dir = 0;
}

//Move the robot forward
void moveForward(Robot* robot) {
    printf("Moving forward...\n");
    robot->x += 10;
    robot->y += 10;
}

//Turn the robot left
void turnLeft(Robot* robot) {
    printf("Turning left...\n");
    robot->dir -= 1;
}

//Turn the robot right
void turnRight(Robot* robot) {
    printf("Turning right...\n");
    robot->dir += 1;
}

//Main function
int main() {
    //Initialize the robot's position and direction
    Robot robot;
    initRobot(&robot);

    //Loop through the movement of the robot
    while (1) {
        //Move the robot forward
        moveForward(&robot);

        //Turn the robot left or right
        if (rand() % 2 == 0) {
            turnLeft(&robot);
        } else {
            turnRight(&robot);
        }

        //Print the robot's current position and direction
        printf("Current position: (%d, %d)\n", robot.x, robot.y);
        printf("Current direction: %d\n", robot.dir);

        //Pause for 1 second
        sleep(1);
    }

    return 0;
}