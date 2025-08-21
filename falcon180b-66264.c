//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define MAX_SPEED 10
#define MAX_TURN 10

struct Point {
    double x;
    double y;
};

struct Robot {
    struct Point position;
    double heading;
    double speed;
    double turn;
};

void initialize_robot(struct Robot *robot) {
    robot->position.x = 0;
    robot->position.y = 0;
    robot->heading = 0;
    robot->speed = 0;
    robot->turn = 0;
}

void update_robot(struct Robot *robot, double dt) {
    robot->position.x += robot->speed * cos(robot->heading) * dt;
    robot->position.y += robot->speed * sin(robot->heading) * dt;
}

void set_robot_speed(struct Robot *robot, double speed) {
    if (speed > MAX_SPEED) {
        speed = MAX_SPEED;
    }
    else if (speed < -MAX_SPEED) {
        speed = -MAX_SPEED;
    }
    robot->speed = speed;
}

void set_robot_turn(struct Robot *robot, double turn) {
    if (turn > MAX_TURN) {
        turn = MAX_TURN;
    }
    else if (turn < -MAX_TURN) {
        turn = -MAX_TURN;
    }
    robot->turn = turn;
}

void move_robot(struct Robot *robot, double dt) {
    set_robot_speed(robot, robot->speed + robot->turn * dt);
    update_robot(robot, dt);
}

int main() {
    srand(time(NULL));

    struct Robot robot;
    initialize_robot(&robot);

    while (1) {
        double speed = rand() % 10 - 5;
        double turn = rand() % 10 - 5;

        set_robot_speed(&robot, speed);
        set_robot_turn(&robot, turn);

        printf("Speed: %.2f, Turn: %.2f\n", speed, turn);

        for (int i = 0; i < 10; i++) {
            move_robot(&robot, 0.1);
            printf("Position: (%.2f, %.2f)\n", robot.position.x, robot.position.y);
        }

        printf("\n");
    }

    return 0;
}