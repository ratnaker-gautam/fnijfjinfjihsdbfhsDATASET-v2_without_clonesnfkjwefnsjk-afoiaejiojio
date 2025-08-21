//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: configurable
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// Define the size of the maze
#define WIDTH 10
#define HEIGHT 10

// Define the possible directions
enum direction {
    NORTH,
    EAST,
    SOUTH,
    WEST,
    NONE
};

// The maze is represented as a 2D array of integers
int maze[HEIGHT][WIDTH];

// The following functions check if a given move is valid
bool is_valid_move(int x, int y, enum direction dir) {
    switch (dir) {
        case NORTH:
            return y > 0 && maze[y - 1][x] == 0;
        case EAST:
            return x < WIDTH - 1 && maze[y][x + 1] == 0;
        case SOUTH:
            return y < HEIGHT - 1 && maze[y + 1][x] == 0;
        case WEST:
            return x > 0 && maze[y][x - 1] == 0;
        default:
            return false;
    }
}

// The following functions move the cursor in a given direction
void move(int *x, int *y, enum direction dir) {
    switch (dir) {
        case NORTH:
            *y -= 1;
            break;
        case EAST:
            *x += 1;
            break;
        case SOUTH:
            *y += 1;
            break;
        case WEST:
            *x -= 1;
            break;
        default:
            break;
    }
}

// The following function finds a path from the start to the end of the maze
bool find_path(int start_x, int start_y, int end_x, int end_y) {
    // Create a stack to store the path
    int stack[HEIGHT * WIDTH][2];
    int top = 0;

    // Push the start position onto the stack
    stack[top][0] = start_x;
    stack[top][1] = start_y;
    top++;

    // While the stack is not empty
    while (top > 0) {
        // Pop the top of the stack
        int x = stack[top - 1][0];
        int y = stack[top - 1][1];
        top--;

        // If the current position is the end position
        if (x == end_x && y == end_y) {
            return true;
        }

        // Try all possible directions
        for (enum direction dir = NORTH; dir <= WEST; dir++) {
            // If the move is valid
            if (is_valid_move(x, y, dir)) {
                // Push the new position onto the stack
                stack[top][0] = x;
                stack[top][1] = y;
                top++;

                // Move the cursor in the given direction
                move(&x, &y, dir);

                // If the move was successful, continue searching
                if (find_path(x, y, end_x, end_y)) {
                    return true;
                }

                // If the move was not successful, move back to the previous position
                move(&x, &y, (enum direction) ((dir + 2) % 4));
            }
        }
    }

    // If the stack is empty, no path was found
    return false;
}

// The main function generates a random maze and finds a path from the start to the end
int main() {
    // Generate a random maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    // Print the maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    // Find a path from the start to the end
    bool path_found = find_path(0, 0, WIDTH - 1, HEIGHT - 1);

    // Print the result
    printf("Path found: %s\n", path_found ? "true" : "false");

    return 0;
}