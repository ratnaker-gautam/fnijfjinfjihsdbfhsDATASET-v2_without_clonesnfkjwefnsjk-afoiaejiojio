//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

//Robot struct
typedef struct {
    double x; //x-coordinate
    double y; //y-coordinate
    double theta; //angle of rotation
} Robot;

//Initialize robot
void initRobot(Robot *robot, double x, double y, double theta) {
    robot->x = x;
    robot->y = y;
    robot->theta = theta;
}

//Print robot position
void printRobot(Robot *robot) {
    printf("Robot position: (%f, %f, %f)\n", robot->x, robot->y, robot->theta);
}

//Move robot forward by distance
void moveForward(Robot *robot, double distance) {
    //Calculate new position
    robot->x += distance * cos(robot->theta);
    robot->y += distance * sin(robot->theta);
}

//Turn robot by angle
void turn(Robot *robot, double angle) {
    //Calculate new angle
    robot->theta += angle;
}

//Main function
int main() {
    //Declare robot
    Robot robot;

    //Initialize robot
    initRobot(&robot, 0.0, 0.0, 0.0);

    //Print initial robot position
    printRobot(&robot);

    //Move robot forward
    moveForward(&robot, 10.0);
    
    //Turn robot left
    turn(&robot, -PI / 2.0);
    
    //Move robot forward
    moveForward(&robot, 5.0);
    
    //Turn robot right
    turn(&robot, PI / 2.0);
    
    //Move robot forward
    moveForward(&robot, 15.0);

    //Print final robot position
    printRobot(&robot);

    return 0;
}