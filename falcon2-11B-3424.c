//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <math.h>
#include <string.h>
#include <pthread.h>

#define NUM_ROBOTS 5
#define ROBOT_LENGTH 0.1
#define MAX_SPEED 2.0
#define TARGET_ANGLE 0.0

typedef struct {
    double x, y;
    double vx, vy;
    double heading;
} robot_t;

robot_t robots[NUM_ROBOTS];

double distance(double x1, double y1, double x2, double y2) {
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

void move_robot(robot_t *robot) {
    robot->heading += robot->vx * ROBOT_LENGTH / (distance(robot->x, robot->y, robot->x + robot->vx * ROBOT_LENGTH, robot->y + robot->vy * ROBOT_LENGTH));
    robot->heading = fmod(robot->heading, 2 * M_PI);
    robot->x += robot->vx * ROBOT_LENGTH;
    robot->y += robot->vy * ROBOT_LENGTH;
}

void simulate(robot_t *robots, int num_robots, double dt) {
    for (int i = 0; i < num_robots; i++) {
        move_robot(&robots[i]);
    }
}

void init_robots(robot_t *robots, int num_robots) {
    for (int i = 0; i < num_robots; i++) {
        robots[i].x = (double)rand() / (double)RAND_MAX;
        robots[i].y = (double)rand() / (double)RAND_MAX;
        robots[i].heading = 0.0;
        robots[i].vx = (double)rand() / (double)RAND_MAX;
        robots[i].vy = (double)rand() / (double)RAND_MAX;
        robots[i].vx = (MAX_SPEED - robots[i].vx) / (MAX_SPEED - robots[i].vx);
        robots[i].vy = (MAX_SPEED - robots[i].vy) / (MAX_SPEED - robots[i].vy);
    }
}

void draw_robots(robot_t *robots, int num_robots) {
    printf("| ");
    for (int i = 0; i < num_robots; i++) {
        printf(" %+.3f | %+.3f | %+.3f %+.3f | ", robots[i].x, robots[i].y, robots[i].heading, robots[i].vx);
        printf(" %+.3f %+.3f | ", robots[i].vy, distance(robots[i].x, robots[i].y, robots[i].x + robots[i].vx * ROBOT_LENGTH, robots[i].y + robots[i].vy * ROBOT_LENGTH));
    }
    printf("\n");
}

int main() {
    robot_t robots[NUM_ROBOTS];
    init_robots(robots, NUM_ROBOTS);

    double dt = 0.01;
    double t = 0.0;

    printf("Initial positions:\n");
    draw_robots(robots, NUM_ROBOTS);

    while (t < 5.0) {
        simulate(robots, NUM_ROBOTS, dt);
        draw_robots(robots, NUM_ROBOTS);
        t += dt;
    }

    return 0;
}