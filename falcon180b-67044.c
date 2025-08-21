//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

// Struct for robot position
typedef struct {
    double x;
    double y;
    double theta;
} RobotPos;

// Function to calculate distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2-x1, 2) + pow(y2-y1, 2));
}

// Function to calculate angle between two vectors
double angle(double x1, double y1, double x2, double y2) {
    double dotProduct = x1*x2 + y1*y2;
    double magnitudes = sqrt(pow(x1, 2) + pow(y1, 2)) * sqrt(pow(x2, 2) + pow(y2, 2));
    return acos(dotProduct / magnitudes);
}

// Function to calculate new robot position based on given speed and direction
RobotPos calculateNewPosition(RobotPos currentPos, double speed, double direction) {
    RobotPos newPos;
    newPos.x = currentPos.x + speed*cos(direction);
    newPos.y = currentPos.y + speed*sin(direction);
    newPos.theta = currentPos.theta;
    return newPos;
}

// Function to move robot
void* moveRobot(void* arg) {
    RobotPos* robotPos = (RobotPos*)arg;
    double speed = 0.1;
    int count = 0;

    while(count < 20) {
        // Calculate new position based on current speed and direction
        RobotPos newPos = calculateNewPosition(*robotPos, speed, robotPos->theta);

        // Update robot position
        *robotPos = newPos;

        // Print current robot position
        printf("Robot at position (%lf, %lf) with theta = %lf\n", robotPos->x, robotPos->y, robotPos->theta);
        count++;

        sleep(1);
    }

    pthread_exit(NULL);
}

// Main function
int main() {
    pthread_t threadID;
    RobotPos robotPos;
    robotPos.x = 0;
    robotPos.y = 0;
    robotPos.theta = 0;

    // Create thread to move robot
    pthread_create(&threadID, NULL, moveRobot, &robotPos);

    // Wait for thread to finish
    pthread_join(threadID, NULL);

    return 0;
}