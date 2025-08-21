//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define GRID_SIZE 10

// Robot structure
typedef struct {
    int x;
    int y;
    char direction;  // N, S, E, W
} Robot;

// Initialize the robot at a given position and direction
void init_robot(Robot *robot, int startX, int startY, char startDirection) {
    robot->x = startX;
    robot->y = startY;
    robot->direction = startDirection;
}

// Function to print the grid with the robot's position
void print_grid(Robot robot) {
    system("clear");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot.y && j == robot.x) {
                printf("[R] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

// Function to move the robot in the current direction
void move_robot(Robot *robot) {
    switch (robot->direction) {
        case 'N':
            if (robot->y > 0) robot->y--;
            break;
        case 'S':
            if (robot->y < GRID_SIZE - 1) robot->y++;
            break;
        case 'E':
            if (robot->x < GRID_SIZE - 1) robot->x++;
            break;
        case 'W':
            if (robot->x > 0) robot->x--;
            break;
    }
}

// Function to change the direction of the robot
void change_direction(Robot *robot, char newDirection) {
    robot->direction = newDirection;
}

// Function to handle signals for graceful exit
void handle_signal(int signal) {
    printf("\nExiting gracefully...\n");
    exit(0);
}

int main() {
    // Install signal handler
    signal(SIGINT, handle_signal);

    Robot myRobot;
    init_robot(&myRobot, 0, 0, 'E');  // Start at (0, 0) facing East
    
    char command;
    bool running = true;

    while (running) {
        print_grid(myRobot);
        printf("Command (w/a/s/d/q): ");
        command = getchar(); // Get user command
        while (getchar() != '\n'); // Clear input buffer
        
        switch (command) {
            case 'w': // Move forward
                move_robot(&myRobot);
                break;
            case 'a': // Turn left
                if (myRobot.direction == 'N') myRobot.direction = 'W';
                else if (myRobot.direction == 'E') myRobot.direction = 'N';
                else if (myRobot.direction == 'S') myRobot.direction = 'E';
                else if (myRobot.direction == 'W') myRobot.direction = 'S';
                break;
            case 'd': // Turn right
                if (myRobot.direction == 'N') myRobot.direction = 'E';
                else if (myRobot.direction == 'E') myRobot.direction = 'S';
                else if (myRobot.direction == 'S') myRobot.direction = 'W';
                else if (myRobot.direction == 'W') myRobot.direction = 'N';
                break;
            case 'q': // Quit the program
                running = false;
                break;
            default:
                printf("Invalid command!\n");
                break;
        }
        sleep(1); // Delay for better visualization
    }

    return 0;
}