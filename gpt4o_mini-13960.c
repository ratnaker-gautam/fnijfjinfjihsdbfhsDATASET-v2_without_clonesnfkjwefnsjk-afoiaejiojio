//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define GRID_SIZE 10

// Robot structure
typedef struct {
    int x;
    int y;
} Robot;

// Function prototypes
void initializeRobot(Robot* robot);
void printGrid(Robot* robot);
void moveRobot(Robot* robot, char direction);
char getch();
void handleExit(int sig);

int main() {
    // Create a robot and initialize its position
    Robot robot;
    initializeRobot(&robot);
    
    // Set up signal handling for graceful exit
    signal(SIGINT, handleExit);
    printf("Control the robot using WASD keys (W: Up, A: Left, S: Down, D: Right). Press Ctrl+C to exit.\n");

    while (1) {
        printGrid(&robot);
        char direction = getch();
        moveRobot(&robot, direction);
    }
    return 0;
}

// Initialize the robot to the starting position
void initializeRobot(Robot* robot) {
    robot->x = GRID_SIZE / 2; // Start in the middle of the grid
    robot->y = GRID_SIZE / 2;
}

// Print the grid with the robot's current position
void printGrid(Robot* robot) {
    system("clear"); // Clear screen for better visualization
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->y && j == robot->x) {
                printf("R "); // Robot's representation
            } else {
                printf(". "); // Empty cell
            }
        }
        printf("\n");
    }
}

// Move the robot based on user input
void moveRobot(Robot* robot, char direction) {
    switch (direction) {
        case 'w':
            if (robot->y > 0) robot->y--; // Move up
            break;
        case 's':
            if (robot->y < GRID_SIZE - 1) robot->y++; // Move down
            break;
        case 'a':
            if (robot->x > 0) robot->x--; // Move left
            break;
        case 'd':
            if (robot->x < GRID_SIZE - 1) robot->x++; // Move right
            break;
        default:
            // Ignore any invalid input
            break;
    }
}

// Function to handle user input without waiting for Enter
char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt); // Get the current terminal attributes
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); // Set new terminal attributes
    ch = getchar(); // Read a character
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // Restore old terminal attributes
    return ch;
}

// Exit handler to restore terminal settings before exit
void handleExit(int sig) {
    // Restore terminal settings here if necessary
    printf("\nExiting the robot control gracefully...\n");
    exit(0);
}