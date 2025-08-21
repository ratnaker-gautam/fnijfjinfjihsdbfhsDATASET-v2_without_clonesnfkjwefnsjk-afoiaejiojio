//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
} Robot;

void print_grid(Robot *robot) {
    printf("\nCurrent Grid (Robot at [%d, %d]):\n", robot->pos.x, robot->pos.y);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->pos.x && j == robot->pos.y) {
                printf(" R "); // R represents the robot
            } else {
                printf(" . "); // . represents empty space
            }
        }
        printf("\n");
    }
    printf("\n");
}

void move_robot(Robot *robot, const char *direction) {
    if (strcmp(direction, "up") == 0) {
        if (robot->pos.x > 0) {
            robot->pos.x--;
        } else {
            printf("Cannot move up, at edge of grid!\n");
        }
    } else if (strcmp(direction, "down") == 0) {
        if (robot->pos.x < GRID_SIZE - 1) {
            robot->pos.x++;
        } else {
            printf("Cannot move down, at edge of grid!\n");
        }
    } else if (strcmp(direction, "left") == 0) {
        if (robot->pos.y > 0) {
            robot->pos.y--;
        } else {
            printf("Cannot move left, at edge of grid!\n");
        }
    } else if (strcmp(direction, "right") == 0) {
        if (robot->pos.y < GRID_SIZE - 1) {
            robot->pos.y++;
        } else {
            printf("Cannot move right, at edge of grid!\n");
        }
    } else {
        printf("Invalid direction! Use 'up', 'down', 'left', or 'right'.\n");
    }
}

void display_menu() {
    printf("Welcome to the Robot Movement Control System!\n");
    printf("Commands:\n");
    printf("  - move <direction>: Move the robot (up, down, left, right)\n");
    printf("  - print: Print the grid\n");
    printf("  - exit: Exit the program\n");
}

int main() {
    Robot robot = {{0, 0}};
    char command[50];
    char direction[10];

    display_menu();
    print_grid(&robot);

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character
        
        if (strncmp(command, "move ", 5) == 0) {
            sscanf(command + 5, "%s", direction);
            move_robot(&robot, direction);
        } else if (strcmp(command, "print") == 0) {
            print_grid(&robot);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }
    
    return 0;
}