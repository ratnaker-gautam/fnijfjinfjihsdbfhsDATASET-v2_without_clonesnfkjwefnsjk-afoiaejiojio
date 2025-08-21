//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_TURN_SPEED 20
#define MIN_TURN_SPEED 1
#define SENSOR_RANGE 10
#define ROBOT_RADIUS 2
#define ROBOT_SIZE 4

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int speed;
    int turn_speed;
    int sensor_range;
    int robot_radius;
    int robot_size;
} Robot;

void init_robot(Robot *robot) {
    robot->position.x = 0;
    robot->position.y = 0;
    robot->speed = MAX_SPEED;
    robot->turn_speed = MAX_TURN_SPEED;
    robot->sensor_range = SENSOR_RANGE;
    robot->robot_radius = ROBOT_RADIUS;
    robot->robot_size = ROBOT_SIZE;
}

int is_collision(Robot *robot, Point obstacle) {
    int distance = sqrt(pow(robot->position.x - obstacle.x, 2) + pow(robot->position.y - obstacle.y, 2));
    return (distance <= robot->sensor_range + obstacle.x - robot->robot_radius);
}

void move_robot(Robot *robot, int direction) {
    robot->position.x += robot->speed * cos(direction);
    robot->position.y += robot->speed * sin(direction);
}

void turn_robot(Robot *robot, int direction) {
    robot->position.x += robot->turn_speed * cos(direction);
    robot->position.y += robot->turn_speed * sin(direction);
}

int main() {
    srand(time(NULL));
    Robot robot;
    init_robot(&robot);

    while (1) {
        int direction = rand() % 360;
        move_robot(&robot, direction);
        if (is_collision(&robot, (Point) {10, 10})) {
            turn_robot(&robot, rand() % 360);
        }
    }

    return 0;
}