//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Robot's position
int x, y;
// Robot's direction
int dir; // 0 = north, 1 = east, 2 = south, 3 = west

// Map size
int map_width, map_height;

// Map obstacles
bool obstacles[100][100]; // true if there is an obstacle at a given position

// Initialize the map
void init_map() {
    // Set map dimensions
    map_width = 100;
    map_height = 100;

    // Initialize obstacles to false
    for (int i = 0; i < map_width; i++) {
        for (int j = 0; j < map_height; j++) {
            obstacles[i][j] = false;
        }
    }

    // Add some obstacles to the map
    obstacles[20][30] = true;
    obstacles[40][50] = true;
    obstacles[60][70] = true;
}

// Initialize the robot
void init_robot() {
    // Set robot's position to the center of the map
    x = map_width / 2;
    y = map_height / 2;

    // Set robot's direction to north
    dir = 0;
}

// Print the map
void print_map() {
    for (int i = 0; i < map_height; i++) {
        for (int j = 0; j < map_width; j++) {
            if (x == j && y == i) {
                // Print the robot
                printf("R");
            } else if (obstacles[j][i]) {
                // Print an obstacle
                printf("#");
            } else {
                // Print a space
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Move the robot forward
void move_forward() {
    switch (dir) {
        case 0: // North
            y--;
            break;
        case 1: // East
            x++;
            break;
        case 2: // South
            y++;
            break;
        case 3: // West
            x--;
            break;
    }

    // Check if the robot has hit an obstacle
    if (obstacles[x][y]) {
        // If so, stop the robot
        printf("Ouch! I hit an obstacle.\n");
        exit(1);
    }
}

// Turn the robot left
void turn_left() {
    dir = (dir + 3) % 4;
}

// Turn the robot right
void turn_right() {
    dir = (dir + 1) % 4;
}

// Main function
int main() {
    // Initialize the map and the robot
    init_map();
    init_robot();

    // Print the initial map
    print_map();

    // Get user input
    char command;
    while (1) {
        printf("Enter a command (f = forward, l = left, r = right, q = quit): ");
        scanf(" %c", &command);

        // Execute the command
        switch (command) {
            case 'f':
                move_forward();
                break;
            case 'l':
                turn_left();
                break;
            case 'r':
                turn_right();
                break;
            case 'q':
                exit(0);
            default:
                printf("Invalid command.\n");
        }

        // Print the updated map
        print_map();
    }

    return 0;
}