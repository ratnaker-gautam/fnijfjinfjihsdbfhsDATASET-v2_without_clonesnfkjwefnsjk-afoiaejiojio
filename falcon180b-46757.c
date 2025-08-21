//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

struct Point {
    int x;
    int y;
};

struct Vector {
    int dx;
    int dy;
};

struct Robot {
    struct Point position;
    struct Vector velocity;
    int heading;
};

void initialize_robot(struct Robot* robot) {
    robot->position.x = 0;
    robot->position.y = 0;
    robot->velocity.dx = 0;
    robot->velocity.dy = 0;
    robot->heading = 0;
}

void move_robot(struct Robot* robot, int distance, int angle) {
    double radians = angle * PI / 180;
    int new_x = robot->position.x + distance * cos(radians);
    int new_y = robot->position.y + distance * sin(radians);

    robot->position.x = new_x;
    robot->position.y = new_y;

    double new_heading = atan2(new_y - robot->position.y, new_x - robot->position.x);
    robot->heading = (int)round(new_heading * 180 / PI);
}

void turn_robot(struct Robot* robot, int angle) {
    double radians = angle * PI / 180;
    double new_heading = robot->heading + radians;

    if (new_heading > 360) {
        new_heading -= 360;
    } else if (new_heading < 0) {
        new_heading += 360;
    }

    robot->heading = (int)round(new_heading);
}

void print_robot_position(struct Robot robot) {
    printf("Position: (%d, %d)\n", robot.position.x, robot.position.y);
    printf("Heading: %d degrees\n", robot.heading);
}

int main() {
    srand(time(NULL));

    struct Robot robot;
    initialize_robot(&robot);

    int x = 0;
    int y = 0;
    int distance = 100;
    int angle = rand() % 360;

    move_robot(&robot, distance, angle);
    print_robot_position(robot);

    int turns = rand() % 4 + 1;

    for (int i = 0; i < turns; i++) {
        int turn_angle = rand() % 360;
        turn_robot(&robot, turn_angle);
        move_robot(&robot, distance, robot.heading);
        print_robot_position(robot);
    }

    return 0;
}