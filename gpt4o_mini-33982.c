//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct Robot {
    char name[MAX_NAME_LENGTH];
    int x;
    int y;
} Robot;

void initialize_robot(Robot *robot, const char *name) {
    strncpy(robot->name, name, MAX_NAME_LENGTH);
    robot->x = 0;
    robot->y = 0;
    printf("%s initialized at positions (%d, %d)\n", robot->name, robot->x, robot->y);
}

void move_forward(Robot *robot, int steps) {
    robot->y += steps;
    printf("%s moved forward by %d steps to positions (%d, %d)\n", robot->name, steps, robot->x, robot->y);
}

void move_backward(Robot *robot, int steps) {
    robot->y -= steps;
    printf("%s moved backward by %d steps to positions (%d, %d)\n", robot->name, steps, robot->x, robot->y);
}

void move_left(Robot *robot, int steps) {
    robot->x -= steps;
    printf("%s moved left by %d steps to positions (%d, %d)\n", robot->name, steps, robot->x, robot->y);
}

void move_right(Robot *robot, int steps) {
    robot->x += steps;
    printf("%s moved right by %d steps to positions (%d, %d)\n", robot->name, steps, robot->x, robot->y);
}

void print_position(Robot *robot) {
    printf("%s current position: (%d, %d)\n", robot->name, robot->x, robot->y);
}

void command_parser(Robot *robot, const char *command) {
    char action[MAX_COMMAND_LENGTH];
    int steps;
    
    if (sscanf(command, "%s %d", action, &steps) >= 1) {
        if (strcmp(action, "forward") == 0) {
            move_forward(robot, steps);
        } else if (strcmp(action, "backward") == 0) {
            move_backward(robot, steps);
        } else if (strcmp(action, "left") == 0) {
            move_left(robot, steps);
        } else if (strcmp(action, "right") == 0) {
            move_right(robot, steps);
        } else if (strcmp(action, "position") == 0) {
            print_position(robot);
        } else if (strcmp(action, "exit") == 0) {
            printf("Exiting program...\n");
            exit(0);
        } else {
            printf("Unknown command: %s\n", action);
        }
    }
}

int main() {
    Robot myRobot;
    char command[MAX_COMMAND_LENGTH];
    
    initialize_robot(&myRobot, "RoboBuddy");
    
    while (1) {
        printf("Enter command (forward <steps>, backward <steps>, left <steps>, right <steps>, position, exit): ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // remove the trailing newline
            command_parser(&myRobot, command);
        }
    }
    
    return 0;
}