//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <signal.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 100
#define MAX_ROTATION 90
#define GRID_SIZE 10

typedef struct {
    float x;
    float y;
    float orientation; // in radians
} Robot;

void initialize_robot(Robot* robot) {
    robot->x = 0;
    robot->y = 0;
    robot->orientation = 0; // facing right (0 radians)
}

void move_forward(Robot* robot, float distance) {
    robot->x += distance * cos(robot->orientation);
    robot->y += distance * sin(robot->orientation);
    printf("Moved Forward: New Position (%.2f, %.2f)\n", robot->x, robot->y);
}

void rotate(Robot* robot, float angle) {
    robot->orientation += angle * (PI / 180); // convert to radians
    if (robot->orientation >= 2 * PI) robot->orientation -= 2 * PI;
    if (robot->orientation < 0) robot->orientation += 2 * PI;
    printf("Rotated: New Orientation (%.2f radians)\n", robot->orientation);
}

void print_position(Robot* robot) {
    printf("Robot Position: (%.2f, %.2f) Orientation: %.2f radians\n", robot->x, robot->y, robot->orientation);
}

void cleanup(int signal) {
    printf("Robot is shutting down...\n");
    exit(0);
}

void move_robot(Robot* robot, int steps) {
    for (int i = 0; i < steps; ++i) {
        move_forward(robot, 1);
        sleep(1);
    }
}

void turn_robot(Robot* robot, float degrees) {
    rotate(robot, degrees);
    sleep(1);
}

int validate_position(float x, float y) {
    if (x < 0 || y < 0 || x >= GRID_SIZE || y >= GRID_SIZE) {
        printf("Out of bounds! Position (%.2f, %.2f) is invalid.\n", x, y);
        return 0;
    }
    return 1;
}

void navigate_obstacle(Robot* robot) {
    // Simple obstacle navigation strategy
    // If the robot hits the boundary, it will rotate and try again
    for (int i = 0; i < 4; ++i) {
        if (validate_position(robot->x, robot->y)) {
            move_robot(robot, 3);
            return;
        }
        turn_robot(robot, 90);
    }
}

int main() {
    signal(SIGINT, cleanup);

    Robot my_robot;
    initialize_robot(&my_robot);
    
    print_position(&my_robot);

    // Basic movement: forward, turn, and navigate
    move_robot(&my_robot, 5);
    navigate_obstacle(&my_robot);
    
    turn_robot(&my_robot, 90); // Turn right
    move_robot(&my_robot, 4);
    navigate_obstacle(&my_robot);
    
    turn_robot(&my_robot, -45); // Turn left
    move_robot(&my_robot, 2);
    navigate_obstacle(&my_robot);
    
    turn_robot(&my_robot, 180); // Turn back
    move_robot(&my_robot, 3);
    navigate_obstacle(&my_robot);
    
    print_position(&my_robot);
    cleanup(0);
    
    return 0;
}