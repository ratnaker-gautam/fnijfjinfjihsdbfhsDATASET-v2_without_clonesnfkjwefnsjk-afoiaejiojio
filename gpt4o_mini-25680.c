//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define PI 3.141592653589793
#define ROBOT_SPEED 1.0 // in units per second
#define MOVE_TOLERANCE 0.01

typedef struct {
    double x;
    double y;
    double orientation; // angle in radians
} Robot;

void initialize_robot(Robot* robot, double x, double y, double orientation) {
    robot->x = x;
    robot->y = y;
    robot->orientation = orientation;
}

void print_robot_status(Robot* robot) {
    printf("Robot Position: (%.2f, %.2f), Orientation: %.2f radians\n", 
            robot->x, robot->y, robot->orientation);
}

void move_robot(Robot* robot, double distance) {
    robot->x += distance * cos(robot->orientation);
    robot->y += distance * sin(robot->orientation);
    print_robot_status(robot);
}

void rotate_robot(Robot* robot, double angle) {
    robot->orientation += angle;
    while (robot->orientation > 2 * PI) {
        robot->orientation -= 2 * PI;
    }
    while (robot->orientation < 0) {
        robot->orientation += 2 * PI;
    }
    print_robot_status(robot);
}

void move_to(Robot* robot, double target_x, double target_y) {
    double dx = target_x - robot->x;
    double dy = target_y - robot->y;
    double distance = sqrt(dx * dx + dy * dy);
    double angle_to_target = atan2(dy, dx);

    double angle_diff = angle_to_target - robot->orientation;

    if (angle_diff > PI) angle_diff -= 2 * PI;
    if (angle_diff < -PI) angle_diff += 2 * PI;

    // Rotate to face the target
    rotate_robot(robot, angle_diff);

    // Move to the target
    while (distance > MOVE_TOLERANCE) {
        move_robot(robot, ROBOT_SPEED);
        dx = target_x - robot->x;
        dy = target_y - robot->y;
        distance = sqrt(dx * dx + dy * dy);
        usleep(100000); // Sleep for 100 ms to simulate time taken to move
    }

    printf("Arrived at target: (%.2f, %.2f)\n", target_x, target_y);
}

void perform_square_pattern(Robot* robot, double side_length) {
    for (int i = 0; i < 4; i++) {
        move_to(robot, robot->x + side_length * cos(robot->orientation), 
                robot->y + side_length * sin(robot->orientation));
        rotate_robot(robot, PI / 2); // Rotate 90 degrees to the right
    }
}

void perform_circle_pattern(Robot* robot, double radius) {
    for (int i = 0; i < 360; i++) {
        double target_x = robot->x + radius * cos(i * PI / 180);
        double target_y = robot->y + radius * sin(i * PI / 180);
        move_to(robot, target_x, target_y);
        usleep(1000); // Sleep for 1 ms to slow down the circle movement
    }
}

int main() {
    Robot my_robot;
    initialize_robot(&my_robot, 0.0, 0.0, 0.0);

    print_robot_status(&my_robot);
    
    printf("\nMoving in a square pattern:\n");
    perform_square_pattern(&my_robot, 2.0);

    printf("\nMoving in a circular pattern:\n");
    perform_circle_pattern(&my_robot, 2.0);

    return EXIT_SUCCESS;
}