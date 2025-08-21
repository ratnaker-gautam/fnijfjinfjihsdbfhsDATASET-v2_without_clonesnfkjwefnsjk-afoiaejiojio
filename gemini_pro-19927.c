//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: secure
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10
#define START_X 0
#define START_Y 0
#define END_X 9
#define END_Y 9

// The maze, represented as a 2D array of characters.
char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
    {'#', '.', '#', '#', '#', '#', '#', '#', '.', '#'},
    {'#', '.', '.', '.', '.', '.', '.', '.', '.', '#'}
};

// A stack of coordinates, used to keep track of the path.
typedef struct {
    int x;
    int y;
} coordinate;

coordinate stack[MAZE_SIZE * MAZE_SIZE];
int stack_top = 0;

// Pushes a coordinate onto the stack.
void push(coordinate c) {
    stack[stack_top++] = c;
}

// Pops a coordinate from the stack.
coordinate pop() {
    return stack[--stack_top];
}

// Checks if a coordinate is valid.
int is_valid(coordinate c) {
    return c.x >= 0 && c.x < MAZE_SIZE && c.y >= 0 && c.y < MAZE_SIZE && maze[c.y][c.x] == '.';
}

// Checks if a coordinate is the end of the maze.
int is_end(coordinate c) {
    return c.x == END_X && c.y == END_Y;
}

// Finds a path through the maze using a depth-first search.
int find_path() {
    // Push the starting coordinate onto the stack.
    coordinate start = {START_X, START_Y};
    push(start);

    // While the stack is not empty, keep searching.
    while (stack_top > 0) {
        // Pop the top coordinate from the stack.
        coordinate current = pop();

        // Check if the coordinate is the end of the maze.
        if (is_end(current)) {
            return 1;
        }

        // Mark the coordinate as visited.
        maze[current.y][current.x] = '#';

        // Push the valid neighbors of the coordinate onto the stack.
        coordinate neighbors[4] = {
            {current.x - 1, current.y},
            {current.x + 1, current.y},
            {current.x, current.y - 1},
            {current.x, current.y + 1}
        };

        for (int i = 0; i < 4; i++) {
            if (is_valid(neighbors[i])) {
                push(neighbors[i]);
            }
        }
    }

    // No path was found.
    return 0;
}

// Prints the maze to the console.
void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Find a path through the maze.
    int found = find_path();

    // Print the maze.
    print_maze();

    // Print whether or not a path was found.
    if (found) {
        printf("Path found!\n");
    } else {
        printf("No path found.\n");
    }

    return 0;
}