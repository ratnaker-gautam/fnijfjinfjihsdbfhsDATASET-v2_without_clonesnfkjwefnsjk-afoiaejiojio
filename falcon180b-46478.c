//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROBOTS 3
#define MAX_X 100
#define MAX_Y 100
#define MAX_SPEED 10
#define MIN_SPEED 1
#define MAX_TURN 45
#define MIN_TURN -45
#define SENSOR_RANGE 10
#define SENSOR_WIDTH 1

// define the robot struct
typedef struct {
    int x;
    int y;
    int speed;
    int turn;
    int sensor_value;
} robot_t;

// initialize the robots
void init_robots(robot_t robots[NUM_ROBOTS]) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].x = rand() % MAX_X;
        robots[i].y = rand() % MAX_Y;
        robots[i].speed = rand() % MAX_SPEED + MIN_SPEED;
        robots[i].turn = rand() % MAX_TURN + MIN_TURN;
        robots[i].sensor_value = 0;
    }
}

// print the robots
void print_robots(robot_t robots[NUM_ROBOTS]) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        printf("Robot %d: (%d, %d) speed: %d turn: %d sensor: %d\n", i, robots[i].x, robots[i].y, robots[i].speed, robots[i].turn, robots[i].sensor_value);
    }
}

// move the robots
void move_robots(robot_t robots[NUM_ROBOTS]) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        // check for obstacles
        if (robots[i].x < SENSOR_RANGE || robots[i].x > MAX_X - SENSOR_RANGE || robots[i].y < SENSOR_RANGE || robots[i].y > MAX_Y - SENSOR_RANGE) {
            robots[i].speed = 0;
        } else {
            // move forward
            robots[i].x += robots[i].speed;
            robots[i].y += robots[i].speed * robots[i].turn / 180;
        }
    }
}

// check for collisions
int check_collisions(robot_t robots[NUM_ROBOTS]) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        for (int j = i + 1; j < NUM_ROBOTS; j++) {
            int dx = abs(robots[i].x - robots[j].x);
            int dy = abs(robots[i].y - robots[j].y);
            if (dx < SENSOR_WIDTH && dy < SENSOR_WIDTH) {
                return 1;
            }
        }
    }
    return 0;
}

// main function
int main() {
    srand(time(NULL));

    robot_t robots[NUM_ROBOTS];
    init_robots(robots);

    while (1) {
        system("clear");
        print_robots(robots);
        move_robots(robots);
        if (check_collisions(robots)) {
            printf("Collision detected!\n");
            break;
        }
        sleep(1);
    }

    return 0;
}