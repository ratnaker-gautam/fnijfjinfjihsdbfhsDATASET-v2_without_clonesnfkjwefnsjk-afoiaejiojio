//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze data structure
typedef struct {
    int x;
    int y;
} Position;

// Define the maze
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' },
    { '#', '.', '.', '.', '.', '.', '.', '.', '.', '#' },
    { '#', '.', '#', '#', '#', '#', '#', '#', '.', '#' },
    { '#', '.', '.', '.', '.', '.', '.', '.', '.', '#' },
    { '#', '.', '#', '#', '#', '#', '#', '#', '.', '#' },
    { '#', '.', '.', '.', '.', '.', '.', '.', '.', '#' },
    { '#', '.', '#', '#', '#', '#', '#', '#', '.', '#' },
    { '#', '.', '.', '.', '.', '.', '.', '.', '.', '#' },
    { '#', '.', '#', '#', '#', '#', '#', '#', '.', '#' },
    { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' }
};

// Define the starting and ending positions
Position start = { 1, 1 };
Position end = { 8, 8 };

// Function to print the maze
void print_maze() {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to find a path through the maze using a depth-first search
int find_path(Position pos) {
    // Check if we have reached the end of the maze
    if (pos.x == end.x && pos.y == end.y) {
        return 1;
    }

    // Mark the current position as visited
    maze[pos.y][pos.x] = '*';

    // Try all possible moves
    int moves[4][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
    for (int i = 0; i < 4; i++) {
        Position next = { pos.x + moves[i][0], pos.y + moves[i][1] };

        // Check if the next move is valid
        if (next.x >= 0 && next.x < MAZE_WIDTH && next.y >= 0 && next.y < MAZE_HEIGHT && maze[next.y][next.x] != '#') {
            // Recursively try to find a path from the next move
            if (find_path(next)) {
                return 1;
            }
        }
    }

    // If no valid moves were found, backtrack
    maze[pos.y][pos.x] = '.';
    return 0;
}

int main() {
    // Print the maze
    print_maze();

    // Find a path through the maze
    if (find_path(start)) {
        printf("A path through the maze was found.\n");
    } else {
        printf("No path through the maze was found.\n");
    }

    return 0;
}