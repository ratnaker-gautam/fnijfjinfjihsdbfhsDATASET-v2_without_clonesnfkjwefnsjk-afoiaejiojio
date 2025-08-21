//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define GRID_SIZE 5
#define EMPTY ' '
#define ROBOT 'R'

// Robot structure to hold the robot's position
typedef struct {
    int x;
    int y;
} Robot;

// Function to initialize the robot's position
void initRobot(Robot *robot) {
    robot->x = 0; // Start at the top-left corner
    robot->y = 0;
}

// Function to display the current grid state
void displayGrid(Robot robot) {
    char grid[GRID_SIZE][GRID_SIZE];

    // Initialize grid with empty spaces
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
    
    // Place the robot in the grid
    grid[robot.y][robot.x] = ROBOT;

    // Print the grid to the console
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("| %c ", grid[i][j]);
        }
        printf("|\n");
    }
}

// Function to move the robot based on user instruction
int moveRobot(Robot *robot, char direction) {
    switch (direction) {
        case 'w': // Move up
            if (robot->y > 0) {
                robot->y--;
            } else {
                printf("Cannot move up, reached the top boundary!\n");
                return 0;
            }
            break;
        case 's': // Move down
            if (robot->y < GRID_SIZE - 1) {
                robot->y++;
            } else {
                printf("Cannot move down, reached the bottom boundary!\n");
                return 0;
            }
            break;
        case 'a': // Move left
            if (robot->x > 0) {
                robot->x--;
            } else {
                printf("Cannot move left, reached the left boundary!\n");
                return 0;
            }
            break;
        case 'd': // Move right
            if (robot->x < GRID_SIZE - 1) {
                robot->x++;
            } else {
                printf("Cannot move right, reached the right boundary!\n");
                return 0;
            }
            break;
        default:
            printf("Invalid input! Use 'w', 'a', 's', or 'd' to move.\n");
            return 0;
    }
    return 1; // Successful move
}

// Main function implementing the robot control system
int main() {
    Robot robot;
    char command;
    
    // Initialize the robot
    initRobot(&robot);
    
    printf("Welcome to the Robot Movement Simulation!\n");
    printf("Control the robot with the following commands:\n");
    printf("  'w' - Move Up\n");
    printf("  's' - Move Down\n");
    printf("  'a' - Move Left\n");
    printf("  'd' - Move Right\n");
    printf("  'q' - Quit\n");

    // Main loop for robot movement control
    do {
        displayGrid(robot);
        printf("Enter command: ");
        command = getchar();
        getchar(); // Consume the newline character
        
        if (command != 'q') {
            if (moveRobot(&robot, command)) {
                // Move was successful
                continue;
            }
        }
        
    } while (command != 'q');

    printf("Thank you for using the Robot Movement Simulation. Goodbye!\n");
    return 0;
}