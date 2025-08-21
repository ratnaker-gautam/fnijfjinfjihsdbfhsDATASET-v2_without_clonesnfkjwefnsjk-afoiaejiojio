//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRID_SIZE 10
#define MAX_COMMANDS 100

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    UNKNOWN
} Command;

typedef struct {
    int x;
    int y;
} Position;

const char *command_names[] = {"UP", "DOWN", "LEFT", "RIGHT", "UNKNOWN"};

void print_grid(Position robot, Position destination) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.y && j == robot.x) {
                printf("[R] ");
            } else if (i == destination.y && j == destination.x) {
                printf("[D] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

Command get_command(const char *input) {
    if (strcmp(input, "UP") == 0) return UP;
    if (strcmp(input, "DOWN") == 0) return DOWN;
    if (strcmp(input, "LEFT") == 0) return LEFT;
    if (strcmp(input, "RIGHT") == 0) return RIGHT;
    return UNKNOWN;
}

void move_robot(Position *robot, Command command) {
    switch (command) {
        case UP: 
            if (robot->y > 0) robot->y--; 
            break;
        case DOWN: 
            if (robot->y < GRID_SIZE - 1) robot->y++; 
            break;
        case LEFT: 
            if (robot->x > 0) robot->x--; 
            break;
        case RIGHT: 
            if (robot->x < GRID_SIZE - 1) robot->x++; 
            break;
        case UNKNOWN: 
            printf("Unknown command!\n");
            break;
    }
}

int main() {
    Position robot = {0, 0};
    Position destination = {GRID_SIZE - 1, GRID_SIZE - 1};
    char command_str[20];
    Command command;
    int command_count = 0;

    printf("Welcome to the Robot Movement Control System!\n");
    printf("Commands available: UP, DOWN, LEFT, RIGHT\n");
    printf("Press 'exit' to stop the program.\n");

    while (command_count < MAX_COMMANDS) {
        print_grid(robot, destination);
        printf("Enter command (1-4) or 'exit': ");
        scanf("%s", command_str);

        if (strcmp(command_str, "exit") == 0) {
            break;
        }

        command = get_command(command_str);
        move_robot(&robot, command);
        command_count++;

        if (robot.x == destination.x && robot.y == destination.y) {
            printf("Congratulations! The robot has reached the destination!\n");
            break;
        }
    }

    printf("Ending the robot movement control program.\n");
    return 0;
}