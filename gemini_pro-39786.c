//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze data structure
typedef struct {
    int x;
    int y;
} Coordinate;

// Define the possible directions
typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

// Define the maze
int maze[MAZE_WIDTH][MAZE_HEIGHT] = {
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

// Define the stack
Coordinate stack[MAZE_WIDTH * MAZE_HEIGHT];
int stack_top = 0;

// Push a coordinate onto the stack
void push(Coordinate coordinate) {
    stack[stack_top++] = coordinate;
}

// Pop a coordinate from the stack
Coordinate pop() {
    return stack[--stack_top];
}

// Check if a coordinate is valid
int is_valid(Coordinate coordinate) {
    return coordinate.x >= 0 && coordinate.x < MAZE_WIDTH && coordinate.y >= 0 && coordinate.y < MAZE_HEIGHT && maze[coordinate.x][coordinate.y] == 0;
}

// Find the path through the maze
Coordinate* find_path() {
    // Initialize the starting position
    Coordinate start = {0, 0};

    // Push the starting position onto the stack
    push(start);

    // While the stack is not empty
    while (stack_top > 0) {
        // Pop the current position from the stack
        Coordinate current = pop();

        // Check if the current position is the goal
        if (current.x == MAZE_WIDTH - 1 && current.y == MAZE_HEIGHT - 1) {
            // Return the path
            return stack;
        }

        // Check if the current position is valid
        if (is_valid(current)) {
            // Mark the current position as visited
            maze[current.x][current.y] = 1;

            // Push the possible next positions onto the stack
            push((Coordinate) {current.x, current.y + 1});
            push((Coordinate) {current.x, current.y - 1});
            push((Coordinate) {current.x + 1, current.y});
            push((Coordinate) {current.x - 1, current.y});
        }
    }

    // No path found
    return NULL;
}

// Print the maze
void print_maze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Find the path through the maze
    Coordinate* path = find_path();

    // Print the path
    if (path != NULL) {
        printf("Path found:\n");
        for (int i = 0; i < stack_top; i++) {
            printf("(%d, %d)\n", path[i].x, path[i].y);
        }
    } else {
        printf("No path found\n");
    }

    // Print the maze
    printf("\nMaze:\n");
    print_maze();

    return 0;
}