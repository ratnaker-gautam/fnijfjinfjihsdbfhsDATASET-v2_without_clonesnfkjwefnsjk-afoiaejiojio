//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 100

// Define the robot's position and orientation
struct robot_pos {
    double x;
    double y;
    double theta;
};

double rand_double(double min, double max) {
    return (double)rand() / RAND_MAX * (max - min) + min;
}

// Move the robot forward by a given distance
void move_forward(struct robot_pos *pos, double distance) {
    pos->x += cos(pos->theta) * distance;
    pos->y += sin(pos->theta) * distance;
}

// Turn the robot left or right by a given angle
void turn_left(struct robot_pos *pos, double angle) {
    pos->theta -= angle;
}

void turn_right(struct robot_pos *pos, double angle) {
    pos->theta += angle;
}

// Move the robot in a given direction for a given distance
void move(struct robot_pos *pos, double distance, double direction) {
    double dx = cos(direction) * distance;
    double dy = sin(direction) * distance;
    pos->x += dx;
    pos->y += dy;
}

// Generate a random movement command for the robot
void random_movement(struct robot_pos *pos) {
    double distance = rand_double(1, MAX_SPEED);
    double direction = rand_double(0, 2 * PI);
    move(pos, distance, direction);
}

int main() {
    struct robot_pos pos;
    pos.x = 0;
    pos.y = 0;
    pos.theta = 0;

    srand(time(NULL));

    while (1) {
        random_movement(&pos);
        printf("Robot moved to (%f, %f)\n", pos.x, pos.y);
        fflush(stdout);
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}