//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 15

// The maze is represented as a 2D array of cells.
// Each cell can be either a wall or a path.
char maze[HEIGHT][WIDTH];

// The player's position in the maze.
int player_x = 1;
int player_y = 1;

// The exit's position in the maze.
int exit_x = WIDTH - 2;
int exit_y = HEIGHT - 2;

// Function to generate a random number between min and max.
int random_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to create a new maze.
void create_maze() {
    // Initialize the maze to all walls.
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';
        }
    }

    // Create a stack to store the cells that need to be visited.
    int stack[WIDTH * HEIGHT];
    int stack_size = 0;

    // Push the starting cell onto the stack.
    stack[stack_size++] = 1 * WIDTH + 1;

    // While the stack is not empty, pop a cell from the stack and visit it.
    while (stack_size > 0) {
        // Pop a cell from the stack.
        int cell = stack[--stack_size];

        // Get the coordinates of the cell.
        int x = cell % WIDTH;
        int y = cell / WIDTH;

        // If the cell is a wall, then mark it as a path and add its neighbors to the stack.
        if (maze[y][x] == '#') {
            maze[y][x] = ' ';

            // Add the north neighbor to the stack.
            if (y > 0 && maze[y - 1][x] == '#') {
                stack[stack_size++] = (y - 1) * WIDTH + x;
            }

            // Add the east neighbor to the stack.
            if (x < WIDTH - 1 && maze[y][x + 1] == '#') {
                stack[stack_size++] = y * WIDTH + (x + 1);
            }

            // Add the south neighbor to the stack.
            if (y < HEIGHT - 1 && maze[y + 1][x] == '#') {
                stack[stack_size++] = (y + 1) * WIDTH + x;
            }

            // Add the west neighbor to the stack.
            if (x > 0 && maze[y][x - 1] == '#') {
                stack[stack_size++] = y * WIDTH + (x - 1);
            }
        }
    }
}

// Function to print the maze to the console.
void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to move the player in the maze.
void move_player(char direction) {
    switch (direction) {
        case 'w':
            if (player_y > 0 && maze[player_y - 1][player_x] != '#') {
                player_y--;
            }
            break;
        case 's':
            if (player_y < HEIGHT - 1 && maze[player_y + 1][player_x] != '#') {
                player_y++;
            }
            break;
        case 'a':
            if (player_x > 0 && maze[player_y][player_x - 1] != '#') {
                player_x--;
            }
            break;
        case 'd':
            if (player_x < WIDTH - 1 && maze[player_y][player_x + 1] != '#') {
                player_x++;
            }
            break;
    }
}

// Function to check if the player has reached the exit.
int check_exit() {
    return player_x == exit_x && player_y == exit_y;
}

// Main function.
int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Create a new maze.
    create_maze();

    // Print the maze to the console.
    print_maze();

    // While the player has not reached the exit, get the player's input and move the player.
    while (!check_exit()) {
        char direction;
        scanf(" %c", &direction);
        move_player(direction);

        // Print the maze to the console.
        print_maze();
    }

    // The player has reached the exit.
    printf("You win!\n");

    return 0;
}