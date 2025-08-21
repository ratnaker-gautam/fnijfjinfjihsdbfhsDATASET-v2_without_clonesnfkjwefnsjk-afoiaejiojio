//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_ROBOTS 5
#define TIME_DELAY 100000

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
    int status;
} robot_t;

robot_t robots[NUM_ROBOTS];
int num_robots = 0;

void *move_robot(void *arg) {
    int id = *(int *) arg;
    robot_t *robot = &robots[id];

    while (robot->status == 1) {
        if (robot->direction == 1) {
            robot->y += robot->speed;
        } else {
            robot->y -= robot->speed;
        }

        if (robot->y >= 20) {
            robot->direction = -1;
        } else if (robot->y <= 0) {
            robot->direction = 1;
        }

        robot->x += robot->speed;

        if (robot->x >= 30) {
            robot->speed = -1;
        } else if (robot->x <= 0) {
            robot->speed = 1;
        }

        usleep(TIME_DELAY);
    }

    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].x = rand() % 31;
        robots[i].y = rand() % 21;
        robots[i].speed = rand() % 2;
        robots[i].direction = rand() % 2;
        robots[i].status = 1;
        num_robots++;
    }

    pthread_t threads[NUM_ROBOTS];

    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_create(&threads[i], NULL, move_robot, &i);
    }

    for (int i = 0; i < NUM_ROBOTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}