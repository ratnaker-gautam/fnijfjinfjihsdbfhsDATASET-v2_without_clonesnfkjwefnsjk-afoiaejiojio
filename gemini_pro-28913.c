//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Maze data
int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

// Current position
int x = 1;
int y = 1;

// Direction (0 = up, 1 = right, 2 = down, 3 = left)
int direction = 0;

// Stack of moves
int stack[100];
int stack_size = 0;

// Check if the current position is a valid move
int is_valid_move(int x, int y) {
    if (x < 0 || x >= MAZE_WIDTH || y < 0 || y >= MAZE_HEIGHT) {
        return 0;
    }
    if (maze[y][x] == 1) {
        return 0;
    }
    return 1;
}

// Push a move onto the stack
void push_move(int x, int y) {
    stack[stack_size++] = x;
    stack[stack_size++] = y;
}

// Pop a move from the stack
void pop_move(int *x, int *y) {
    stack_size -= 2;
    *x = stack[stack_size];
    *y = stack[stack_size + 1];
}

// Try to find a path through the maze
int find_path() {
    while (1) {
        // Check if we have reached the goal
        if (x == MAZE_WIDTH - 2 && y == MAZE_HEIGHT - 2) {
            return 1;
        }

        // Try to move in the current direction
        int new_x = x;
        int new_y = y;
        switch (direction) {
            case 0: new_y--; break;
            case 1: new_x++; break;
            case 2: new_y++; break;
            case 3: new_x--; break;
        }

        // Check if the move is valid
        if (is_valid_move(new_x, new_y)) {
            // Push the move onto the stack
            push_move(x, y);

            // Move to the new position
            x = new_x;
            y = new_y;

            // Try to find a path from the new position
            if (find_path()) {
                return 1;
            }

            // If we can't find a path from the new position, pop the move from the stack
            pop_move(&x, &y);
        }

        // Try the next direction
        direction = (direction + 1) % 4;
    }

    return 0;
}

// Print the maze
void print_maze() {
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            if (x == 1 && y == 1) {
                printf("S"); // Start
            } else if (x == MAZE_WIDTH - 2 && y == MAZE_HEIGHT - 2) {
                printf("E"); // End
            } else if (maze[y][x] == 1) {
                printf("#"); // Wall
            } else if (x == x && y == y) {
                printf("."); // Current position
            } else {
                printf(" "); // Open space
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Find a path through the maze
    int found_path = find_path();

    // Print the maze
    print_maze();

    // Print the result
    if (found_path) {
        printf("Path found!\n");
    } else {
        printf("No path found!\n");
    }

    return 0;
}