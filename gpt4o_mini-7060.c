//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define GRID_SIZE 5

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char grid[GRID_SIZE][GRID_SIZE];
} Robot;

void initialize_grid(Robot *robot) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            robot->grid[i][j] = '.'; // Empty space
        }
    }
    robot->pos.x = 0;
    robot->pos.y = 0;
    robot->grid[robot->pos.x][robot->pos.y] = 'R'; // Robot's initial position
}

void print_grid(Robot *robot) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", robot->grid[i][j]);
        }
        printf("\n");
    }
}

void move_robot(Robot *robot, int new_x, int new_y) {
    if (new_x >= 0 && new_x < GRID_SIZE && new_y >= 0 && new_y < GRID_SIZE) {
        // Update the grid and robot's position
        robot->grid[robot->pos.x][robot->pos.y] = '.'; // Clear the old position
        robot->pos.x = new_x;
        robot->pos.y = new_y;
        robot->grid[robot->pos.x][robot->pos.y] = 'R'; // Set the new position
    } else {
        printf("Move out of bounds!\n");
    }
}

void process_command(Robot *robot, const char *command) {
    if (strcmp(command, "w") == 0) {
        move_robot(robot, robot->pos.x - 1, robot->pos.y);
    } else if (strcmp(command, "s") == 0) {
        move_robot(robot, robot->pos.x + 1, robot->pos.y);
    } else if (strcmp(command, "a") == 0) {
        move_robot(robot, robot->pos.x, robot->pos.y - 1);
    } else if (strcmp(command, "d") == 0) {
        move_robot(robot, robot->pos.x, robot->pos.y + 1);
    } else {
        printf("Invalid command! Use W (up), A (left), S (down), D (right).\n");
    }
}

int main() {
    Robot robot;
    char command[MAX_COMMAND_LENGTH];

    initialize_grid(&robot);

    while (1) {
        print_grid(&robot);
        printf("Enter command (w/a/s/d to move, q to quit): ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "q") == 0) {
            printf("Exiting the program.\n");
            break;
        }

        process_command(&robot, command);
    }

    return 0;
}