//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 100
#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
} Robot;

void initializeRobot(Robot* r) {
    r->x = GRID_SIZE / 2; // Start in the middle of the grid
    r->y = GRID_SIZE / 2;
}

void printGrid(Robot* r) {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == r->y && j == r->x) {
                printf("R ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("Robot Position: (%d, %d)\n", r->x, r->y);
    printf("Enter command (WASD for movement, Q to quit): ");
}

void moveRobot(Robot* r, char command) {
    switch (toupper(command)) {
        case 'W': // Move Up
            if (r->y > 0) r->y--;
            break;
        case 'S': // Move Down
            if (r->y < GRID_SIZE - 1) r->y++;
            break;
        case 'A': // Move Left
            if (r->x > 0) r->x--;
            break;
        case 'D': // Move Right
            if (r->x < GRID_SIZE - 1) r->x++;
            break;
        case 'Q': // Quit
            exit(0);
        default:
            printf("Invalid command. Please use WASD for movement or Q to quit.\n");
            break;
    }
}

int main() {
    Robot robot;
    char command[MAX_COMMAND_LENGTH];

    initializeRobot(&robot);

    while (1) {
        printGrid(&robot);
        if (fgets(command, MAX_COMMAND_LENGTH, stdin) != NULL) {
            moveRobot(&robot, command[0]);
        }
        usleep(500000); // Adding a half-second delay to slow down the input loop
    }

    return 0;
}