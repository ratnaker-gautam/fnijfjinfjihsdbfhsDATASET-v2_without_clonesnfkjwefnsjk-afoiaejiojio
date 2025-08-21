//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define PI 3.14159265
#define MAX_SPEED 1.0
#define MIN_SPEED 0.1
#define TURNING_TICKS 100
#define MOVEMENT_TICKS 200

typedef struct {
    double x;      // Robot's X position
    double y;      // Robot's Y position
    double angle;  // Robot's orientation in radians
    double speed;  // Current speed of the robot
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->angle = 0.0; // Facing right
    robot->speed = MIN_SPEED;
}

void updatePosition(Robot *robot, double distance) {
    robot->x += distance * cos(robot->angle);
    robot->y += distance * sin(robot->angle);
}

void turn(Robot *robot, double angleChange) {
    robot->angle += angleChange;
    if (robot->angle < 0) 
        robot->angle += 2 * PI;
    if (robot->angle >= 2 * PI) 
        robot->angle -= 2 * PI;
}

void moveForward(Robot *robot, double distance) {
    updatePosition(robot, distance);
    printf("Moving Forward: New Position (%.2f, %.2f)\n", robot->x, robot->y);
}

void moveBackward(Robot *robot, double distance) {
    updatePosition(robot, -distance);
    printf("Moving Backward: New Position (%.2f, %.2f)\n", robot->x, robot->y);
}

void printRobotStatus(Robot *robot) {
    printf("Robot Status: Position (%.2f, %.2f), Angle (%.2f degrees), Speed (%.2f)\n",
           robot->x, robot->y, robot->angle * (180.0 / PI), robot->speed);
}

void accelerate(Robot *robot, double increment) {
    robot->speed += increment;
    if (robot->speed > MAX_SPEED) robot->speed = MAX_SPEED;
    else if (robot->speed < MIN_SPEED) robot->speed = MIN_SPEED;
    printf("Accelerating: Speed adjusted to %.2f\n", robot->speed);
}

void decelerate(Robot *robot, double decrement) {
    robot->speed -= decrement;
    if (robot->speed < MIN_SPEED) robot->speed = MIN_SPEED;
    printf("Decelerating: Speed adjusted to %.2f\n", robot->speed);
}

void randomMovement(Robot *robot) {
    for (int i = 0; i < 5; i++) {
        double angleChange = (rand() % 360 - 180) * (PI / 180.0);
        turn(robot, angleChange);
        
        double moveDistance = (rand() % 5 + 1) * robot->speed;
        moveForward(robot, moveDistance);
        
        sleep(1); // Wait 1 second before next movement
        printRobotStatus(robot);
    }
}

int main(void) {
    Robot myRobot;
    initializeRobot(&myRobot);
    printRobotStatus(&myRobot);
    
    accelerate(&myRobot, 0.3);
    
    randomMovement(&myRobot);
    
    decelerate(&myRobot, 0.2);
    
    moveBackward(&myRobot, 2);
    
    turn(&myRobot, PI / 4); // Turn 45 degrees
    moveForward(&myRobot, 3);
    
    turn(&myRobot, -PI / 2); // Turn -90 degrees
    moveForward(&myRobot, 2);
    
    printRobotStatus(&myRobot);
    
    return 0;
}