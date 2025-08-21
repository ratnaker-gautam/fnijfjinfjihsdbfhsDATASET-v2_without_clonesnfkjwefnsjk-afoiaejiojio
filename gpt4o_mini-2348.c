//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265
#define MAX_MOVES 10
#define MOVE_DISTANCE 1.0

typedef struct {
    double x;
    double y;
    double angle; // in degrees
} Robot;

void initialize_robot(Robot *robot) {
    robot->x = 0.0;
    robot->y = 0.0;
    robot->angle = 0.0;
}

void print_robot_position(Robot *robot) {
    printf("Current Position: (%.2f, %.2f) - Orientation: %.2f degrees\n", robot->x, robot->y, robot->angle);
}

void move_forward(Robot *robot) {
    robot->x += MOVE_DISTANCE * cos(robot->angle * PI / 180);
    robot->y += MOVE_DISTANCE * sin(robot->angle * PI / 180);
}

void rotate(Robot *robot, double degrees) {
    robot->angle += degrees;
    robot->angle = fmod(robot->angle, 360.0); // Normalize angle
    if (robot->angle < 0.0) {
        robot->angle += 360.0; // Ensure positive angle
    }
}

void perform_random_moves(Robot *robot) {
    srand(time(NULL));
    for (int i = 0; i < MAX_MOVES; ++i) {
        int action = rand() % 3; // Choose between move, rotate left, rotate right
        
        if (action == 0) {
            printf("Move Forward\n");
            move_forward(robot);
        } else if (action == 1) {
            printf("Rotate Left\n");
            rotate(robot, rand() % 90 + 1); // Rotate left 1 to 90 degrees
        } else {
            printf("Rotate Right\n");
            rotate(robot, -(rand() % 90 + 1)); // Rotate right 1 to 90 degrees
        }

        print_robot_position(robot);
        usleep(500000); // Wait for 0.5 seconds
    }
}

void perform_pattern_moves(Robot *robot) {
    double angles[] = {0, 90, 180, 270};
    for (int j = 0; j < 4; ++j) {
        printf("Turning to %f degrees\n", angles[j]);
        rotate(robot, angles[j] - robot->angle);
        printf("Moving Forward\n");
        move_forward(robot);
        print_robot_position(robot);
        usleep(500000); // Wait for 0.5 seconds
    }
}

int main() {
    Robot myRobot;
    initialize_robot(&myRobot);
    
    printf("Welcome to the Mind-Bending Robot Movement Experience!\n");
    
    // Perform random movements
    perform_random_moves(&myRobot);
    
    // Perform a pattern of moves
    printf("\nNow performing a square pattern move:\n");
    perform_pattern_moves(&myRobot);

    printf("\nFinal Position: (%.2f, %.2f) - Final Orientation: %.2f degrees\n", myRobot.x, myRobot.y, myRobot.angle);
    
    return 0;
}