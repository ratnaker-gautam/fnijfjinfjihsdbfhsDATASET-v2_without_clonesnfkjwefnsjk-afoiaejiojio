//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define MAX_STEPS 100
#define GRID_SIZE 10

typedef struct {
    int x;
    int y;
    char symbol;
} Robot;

void initialize_robot(Robot *robot, int start_x, int start_y, char symbol) {
    robot->x = start_x;
    robot->y = start_y;
    robot->symbol = symbol;
}

void print_grid(Robot robot) {
    system("clear"); // Clear the terminal screen
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.y && j == robot.x) {
                printf("%c ", robot.symbol);
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

bool move_robot(Robot *robot, char direction) {
    switch (direction) {
        case 'w': // Move up
            if (robot->y > 0) {
                robot->y--;
                return true;
            }
            break;
        case 's': // Move down
            if (robot->y < GRID_SIZE - 1) {
                robot->y++;
                return true;
            }
            break;
        case 'a': // Move left
            if (robot->x > 0) {
                robot->x--;
                return true;
            }
            break;
        case 'd': // Move right
            if (robot->x < GRID_SIZE - 1) {
                robot->x++;
                return true;
            }
            break;
        default:
            return false; // Invalid direction
    }
    return false; // Move failed
}

void quit_handler(int signum) {
    printf("\nQuitting the program!\n");
    exit(0);
}

int main() {
    signal(SIGINT, quit_handler); // Handle Ctrl+C signal

    Robot robot;
    char input;
    int steps = 0;

    initialize_robot(&robot, 0, 0, 'R'); // Initialize robot at (0,0) with symbol 'R'
    
    printf("Control the robot using W (up), A (left), S (down), D (right). Press Ctrl+C to quit.\n");
    
    while (steps < MAX_STEPS) {
        print_grid(robot);
        
        printf("Enter direction (W/A/S/D): ");
        input = getchar();
        while (getchar() != '\n'); // Clear the input buffer

        if (move_robot(&robot, input)) {
            steps++;
            printf("Moved! Total steps: %d\n", steps);
        } else {
            printf("Invalid move or out of bounds!\n");
        }

        usleep(200000); // Sleep for 200 milliseconds
    }

    printf("Maximum steps reached. Exiting...\n");
    return 0;
}