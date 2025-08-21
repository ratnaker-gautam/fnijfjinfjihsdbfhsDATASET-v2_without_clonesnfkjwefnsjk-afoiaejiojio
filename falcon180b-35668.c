//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define robot movement constants
#define MOVE_SPEED 0.5
#define TURN_SPEED 0.5

// Define robot position and orientation
typedef struct {
    double x;
    double y;
    double theta;
} RobotPos;

void move(RobotPos *pos, double speed, double turn) {
    double dx = speed * cos(pos->theta);
    double dy = speed * sin(pos->theta);
    pos->x += dx;
    pos->y += dy;
    pos->theta += turn;
}

void turn(RobotPos *pos, double turn) {
    pos->theta += turn;
}

void print_pos(RobotPos *pos) {
    printf("Robot position: (%lf, %lf, %lf)\n", pos->x, pos->y, pos->theta);
}

int main() {
    RobotPos pos;
    pos.x = 0;
    pos.y = 0;
    pos.theta = 0;

    // Move the robot forward
    move(&pos, MOVE_SPEED, 0);
    print_pos(&pos);

    // Turn the robot right
    turn(&pos, TURN_SPEED);
    print_pos(&pos);

    // Move the robot forward again
    move(&pos, MOVE_SPEED, 0);
    print_pos(&pos);

    // Turn the robot left
    turn(&pos, -TURN_SPEED);
    print_pos(&pos);

    // Move the robot backward
    move(&pos, -MOVE_SPEED, 0);
    print_pos(&pos);

    // Turn the robot right again
    turn(&pos, TURN_SPEED);
    print_pos(&pos);

    // Move the robot forward one more time
    move(&pos, MOVE_SPEED, 0);
    print_pos(&pos);

    return 0;
}