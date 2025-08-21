//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10
#define MAX_STEPS 50

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    Position position;
    Direction direction;
} Robot;

void initialize_robot(Robot *robot) {
    robot->position.x = GRID_SIZE / 2;
    robot->position.y = GRID_SIZE / 2;
    robot->direction = UP;
}

int move_robot(Robot *robot) {
    switch (robot->direction) {
        case UP:
            if (robot->position.y < GRID_SIZE - 1) {
                robot->position.y++;
                return 1;
            }
            break;
        case DOWN:
            if (robot->position.y > 0) {
                robot->position.y--;
                return 1;
            }
            break;
        case LEFT:
            if (robot->position.x > 0) {
                robot->position.x--;
                return 1;
            }
            break;
        case RIGHT:
            if (robot->position.x < GRID_SIZE - 1) {
                robot->position.x++;
                return 1;
            }
            break;
    }
    return 0;
}

void change_direction(Robot *robot, Direction new_direction) {
    robot->direction = new_direction;
}

void print_position(Robot *robot) {
    printf("Robot is at position (%d, %d) facing direction %d.\n", 
            robot->position.x, robot->position.y, robot->direction);
}

void random_direction(Robot *robot) {
    robot->direction = rand() % 4;
}

void simulate_robot_movements() {
    Robot robot;
    initialize_robot(&robot);
    print_position(&robot);

    for (int step = 0; step < MAX_STEPS; step++) {
        random_direction(&robot);
        if (move_robot(&robot)) {
            print_position(&robot);
        } else {
            printf("Movement blocked, staying at (%d, %d).\n", robot.position.x, robot.position.y);
        }
        usleep(500000); // Sleep for 0.5 seconds
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    simulate_robot_movements();
    return 0;
}