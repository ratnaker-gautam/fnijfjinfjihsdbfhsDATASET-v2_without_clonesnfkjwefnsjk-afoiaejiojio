//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

// Constants
#define PI 3.14159265358979323846
#define MAX_SPEED 100
#define MIN_SPEED 0
#define DIST_THRESHOLD 5

// Struct for robot configuration
typedef struct {
    float x;
    float y;
    float orientation; // In degrees
    int speed;
} Robot;

// Function to initialize the robot
void initRobot(Robot *robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->orientation = 0.0;
    robot->speed = 50; // Set default speed
}

// Function to calculate distance to a point
float calculateDistance(Robot *robot, float targetX, float targetY) {
    return sqrt(pow(targetX - robot->x, 2) + pow(targetY - robot->y, 2));
}

// Function to rotate the robot
void rotate(Robot *robot, float angle) {
    robot->orientation += angle;
    if (robot->orientation >= 360.0) {
        robot->orientation -= 360.0;
    } else if (robot->orientation < 0.0) {
        robot->orientation += 360.0;
    }
    printf("Rotated to orientation: %.2f degrees\n", robot->orientation);
}

// Function to move the robot forward
void moveForward(Robot *robot) {
    robot->x += robot->speed * cos(robot->orientation * PI / 180);
    robot->y += robot->speed * sin(robot->orientation * PI / 180);
    printf("Moved to position: (%.2f, %.2f)\n", robot->x, robot->y);
}

// Main control function for the robot movement
void moveToTarget(Robot *robot, float targetX, float targetY) {
    printf("Moving to target position: (%.2f, %.2f)\n", targetX, targetY);
    while (calculateDistance(robot, targetX, targetY) > DIST_THRESHOLD) {
        float angleToTarget = atan2(targetY - robot->y, targetX - robot->x) * 180 / PI;
        float angleDifference = angleToTarget - robot->orientation;

        // Normalize angle difference
        while (angleDifference > 180) {
            angleDifference -= 360;
        }
        while (angleDifference < -180) {
            angleDifference += 360;
        }

        // Rotate to the target direction
        if (fabs(angleDifference) > 1.0) {
            if (angleDifference > 0) {
                rotate(robot, fmin(angleDifference, 5.0)); // Rotate 5 degrees max
            } else {
                rotate(robot, fmax(angleDifference, -5.0));
            }
        } else {
            moveForward(robot);
        }
        
        // Simulate delay to mimic real robot movement
        usleep(500000); // Sleep for 0.5 seconds
    }
    printf("Reached target position: (%.2f, %.2f)\n", robot->x, robot->y);
}

// Function to simulate a random move sequence for the robot
void randomMoveSequence(Robot *robot) {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        float randomX = (rand() % 200) - 100; // Random X between -100 and 100
        float randomY = (rand() % 200) - 100; // Random Y between -100 and 100
        moveToTarget(robot, randomX, randomY);
        sleep(1); // Pause for 1 second between moves
    }
}

// Main function
int main() {
    Robot myRobot;
    initRobot(&myRobot);
    
    printf("Robot initialized at position: (%.2f, %.2f) with orientation: %.2f degrees\n",
           myRobot.x, myRobot.y, myRobot.orientation);
    
    randomMoveSequence(&myRobot);
    
    return 0;
}