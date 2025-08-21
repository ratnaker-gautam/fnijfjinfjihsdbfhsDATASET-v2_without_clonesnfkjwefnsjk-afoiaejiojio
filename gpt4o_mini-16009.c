//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: standalone
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define ROBOT 'R'
#define OBSTACLE 'X'

typedef struct {
    int x;
    int y;
} Position;

char grid[GRID_SIZE][GRID_SIZE];
Position robot_position;

// Function to initialize the grid
void initialize_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = EMPTY;
        }
    }
}

// Function to place the robot in the grid
void place_robot() {
    robot_position.x = GRID_SIZE / 2;
    robot_position.y = GRID_SIZE / 2;
    grid[robot_position.x][robot_position.y] = ROBOT;
}

// Function to display the grid
void display_grid() {
    printf("\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("| %c ", grid[i][j]);
        }
        printf("|\n");
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("-----");
        }
        printf("\n");
    }
}

// Function to place obstacles in the grid
void place_obstacles() {
    int num_obstacles = 5;
    for (int i = 0; i < num_obstacles; i++) {
        int x = rand() % GRID_SIZE;
        int y = rand() % GRID_SIZE;
        while (grid[x][y] != EMPTY) {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        }
        grid[x][y] = OBSTACLE;
    }
}

// Function to move the robot
void move_robot(char direction) {
    int new_x = robot_position.x;
    int new_y = robot_position.y;

    switch(direction) {
        case 'w': // Move up
            new_x--;
            break;
        case 's': // Move down
            new_x++;
            break;
        case 'a': // Move left
            new_y--;
            break;
        case 'd': // Move right
            new_y++;
            break;
        default:
            printf("Invalid direction! Use 'w', 'a', 's', or 'd'.\n");
            return;
    }

    // Check boundaries and obstacles
    if (new_x >= 0 && new_x < GRID_SIZE && new_y >= 0 && new_y < GRID_SIZE) {
        if (grid[new_x][new_y] == EMPTY) {
            grid[robot_position.x][robot_position.y] = EMPTY; // Clear old position
            robot_position.x = new_x;
            robot_position.y = new_y;
            grid[robot_position.x][robot_position.y] = ROBOT; // Set new position
        } else if (grid[new_x][new_y] == OBSTACLE) {
            printf("Obstacle encountered! Can't move there.\n");
        }
    } else {
        printf("Move out of bounds! Try again.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_grid();
    place_robot();
    place_obstacles();

    char command;

    while (1) {
        display_grid();
        printf("Enter command (w/a/s/d to move, q to quit): ");
        scanf(" %c", &command); // Read a command

        if (command == 'q') {
            printf("Exiting program...\n");
            break; // Exit the loop and terminate the program
        }
        
        move_robot(command);
        sleep(1); // Slow down the loop for better visibility
    }

    return 0;
}