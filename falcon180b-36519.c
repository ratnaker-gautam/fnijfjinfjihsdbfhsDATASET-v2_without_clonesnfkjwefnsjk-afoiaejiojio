//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NUM_ROBOTS 5
#define NUM_COMMANDS 4
#define NUM_TURNS 100

struct robot {
    int id;
    int x;
    int y;
    int direction;
};

struct command {
    int robot_id;
    int command_type;
};

void initialize_robots(struct robot *robots) {
    for (int i = 0; i < NUM_ROBOTS; i++) {
        robots[i].id = i;
        robots[i].x = i;
        robots[i].y = i;
        robots[i].direction = 0;
    }
}

void move_robot(struct robot *robot) {
    switch (robot->direction) {
        case 0:
            robot->y++;
            break;
        case 1:
            robot->x++;
            break;
        case 2:
            robot->y--;
            break;
        case 3:
            robot->x--;
            break;
    }
}

void turn_robot(struct robot *robot, int turn_type) {
    switch (turn_type) {
        case 0:
            robot->direction = (robot->direction + 1) % 4;
            break;
        case 1:
            robot->direction = (robot->direction + 3) % 4;
            break;
        case 2:
            robot->direction = (robot->direction - 1 + 4) % 4;
            break;
        case 3:
            robot->direction = (robot->direction - 3 + 4) % 4;
            break;
    }
}

void handle_command(struct robot *robots, struct command *command) {
    struct robot *robot = &robots[command->robot_id];
    switch (command->command_type) {
        case 0:
            move_robot(robot);
            break;
        case 1:
            turn_robot(robot, 0);
            break;
        case 2:
            turn_robot(robot, 1);
            break;
        case 3:
            turn_robot(robot, 2);
            break;
        case 4:
            turn_robot(robot, 3);
            break;
    }
}

int main() {
    struct robot robots[NUM_ROBOTS];
    initialize_robots(robots);

    for (int i = 0; i < NUM_COMMANDS; i++) {
        int robot_id = rand() % NUM_ROBOTS;
        int command_type = rand() % NUM_COMMANDS;
        struct command command = {.robot_id = robot_id,.command_type = command_type};
        handle_command(robots, &command);
    }

    for (int j = 0; j < NUM_TURNS; j++) {
        for (int i = 0; i < NUM_ROBOTS; i++) {
            struct robot *robot = &robots[i];
            move_robot(robot);
        }
    }

    for (int i = 0; i < NUM_ROBOTS; i++) {
        printf("Robot %d is at (%d, %d)\n", i, robots[i].x, robots[i].y);
    }

    return 0;
}