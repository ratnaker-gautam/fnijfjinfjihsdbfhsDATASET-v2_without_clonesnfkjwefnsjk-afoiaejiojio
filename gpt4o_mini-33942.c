//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_SPEED 5
#define MAX_POSITION 100

typedef struct {
    int position;
    int speed;
} Robot;

void initRobot(Robot *robot) {
    robot->position = 0;
    robot->speed = 0;
}

void setSpeed(Robot *robot, int speed) {
    if (speed < 0) {
        robot->speed = 0;
    } else if (speed > MAX_SPEED) {
        robot->speed = MAX_SPEED;
    } else {
        robot->speed = speed;
    }
}

void moveForward(Robot *robot) {
    if (robot->position + robot->speed <= MAX_POSITION) {
        robot->position += robot->speed;
    } else {
        robot->position = MAX_POSITION; // Cap at max position
    }
    printf("Moving forward: New Position: %d\n", robot->position);
}

void moveBackward(Robot *robot) {
    if (robot->position - robot->speed >= 0) {
        robot->position -= robot->speed;
    } else {
        robot->position = 0; // Cap at minimum position
    }
    printf("Moving backward: New Position: %d\n", robot->position);
}

void stopRobot(Robot *robot) {
    robot->speed = 0;
    printf("Robot stopped at Position: %d\n", robot->position);
}

void checkPosition(Robot *robot) {
    if (robot->position == 0) {
        printf("Robot is at the starting position.\n");
    } else if (robot->position == MAX_POSITION) {
        printf("Robot has reached the maximum position.\n");
    } else {
        printf("Robot is currently at Position: %d\n", robot->position);
    }
}

void displayStatus(Robot *robot) {
    printf("Current Speed: %d, Current Position: %d\n", robot->speed, robot->position);
}

void runSimulation() {
    Robot r1;
    initRobot(&r1);

    setSpeed(&r1, 2);
    for (int i = 0; i < 5; i++) {
        moveForward(&r1);
        displayStatus(&r1);
        usleep(500000); // Sleep for 0.5 seconds
    }

    stopRobot(&r1);
    checkPosition(&r1);

    setSpeed(&r1, 3);
    for (int i = 0; i < 5; i++) {
        moveBackward(&r1);
        displayStatus(&r1);
        usleep(500000); // Sleep for 0.5 seconds
    }

    stopRobot(&r1);
    checkPosition(&r1);

    setSpeed(&r1, 1);
    printf("Increasing speed and moving to the right...\n");
    for (int i = 0; i < 10; i++) {
        moveForward(&r1);
        displayStatus(&r1);
        usleep(500000); // Sleep for 0.5 seconds
    }

    stopRobot(&r1);
    setSpeed(&r1, 4); // Set to a higher speed
    printf("At maximum speed, moving backward...\n");
    for (int i = 0; i < 10; i++) {
        moveBackward(&r1);
        displayStatus(&r1);
        usleep(500000); // Sleep for 0.5 seconds
    }

    stopRobot(&r1);
}

int main() {
    printf("Starting Robot Movement Simulation...\n");
    runSimulation();
    printf("Simulation Complete.\n");
    return 0;
}