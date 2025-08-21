//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_MOVE_SPEED 100
#define MIN_MOVE_SPEED 1
#define MIN_TURN_SPEED 1
#define MAX_TURN_SPEED 100

struct robot {
    int x;
    int y;
    int speed;
    int turn_speed;
};

void *move_robot(void *param) {
    struct robot *robot = (struct robot *) param;
    while (1) {
        if (robot->speed > 0) {
            robot->x += robot->speed;
        } else if (robot->speed < 0) {
            robot->x -= robot->speed;
        }
        if (robot->turn_speed > 0) {
            robot->y += robot->turn_speed;
        } else if (robot->turn_speed < 0) {
            robot->y -= robot->turn_speed;
        }
        robot->speed -= robot->turn_speed;
        usleep(100000);
    }
    return NULL;
}

int main() {
    pthread_t robot_thread;
    struct robot robot;
    robot.x = 0;
    robot.y = 0;
    robot.speed = MAX_MOVE_SPEED;
    robot.turn_speed = MIN_TURN_SPEED;

    pthread_create(&robot_thread, NULL, move_robot, &robot);

    while (1) {
        robot.speed = rand() % (MAX_MOVE_SPEED - MIN_MOVE_SPEED + 1) + MIN_MOVE_SPEED;
        robot.turn_speed = rand() % (MAX_TURN_SPEED - MIN_TURN_SPEED + 1) + MIN_TURN_SPEED;
        usleep(100000);
    }

    return 0;
}