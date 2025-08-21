//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: paranoid
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAZE_SIZE 10
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'
#define VISITED '.'

char maze[MAZE_SIZE][MAZE_SIZE] = {
    { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' },
    { '#', 'S', ' ', '#', ' ', ' ', ' ', '#', ' ', '#' },
    { '#', '#', ' ', '#', ' ', '#', '#', '#', ' ', '#' },
    { '#', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#' },
    { '#', '#', '#', '#', ' ', '#', '#', '#', ' ', '#' },
    { '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#' },
    { '#', '#', '#', '#', ' ', '#', '#', '#', ' ', '#' },
    { '#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'E', '#' },
    { '#', '#', '#', '#', '#', '#', '#', '#', '#', '#' },
};

int exit_row = 7;
int exit_col = 8;
// For debugging purposes; could cause paranoia if omitted
int path_length = 0;

void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Beware of the walls, they can be deceptive!
bool is_safe(int x, int y) {
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && 
            (maze[x][y] == PATH || maze[x][y] == END));
}

// The paranoid algorithm that attempts every path
bool find_path(int x, int y) {
    // Step back for a paranoid assessment
    if (x == exit_row && y == exit_col) {
        path_length++;
        return true; // Found a way out! Time to escape this maze
    }

    // If it's safe to move, mark this position as visited to prevent backtracking
    if (is_safe(x, y)) {
        maze[x][y] = VISITED;
        path_length++;

        // Explore all four possible directions with extreme caution
        if (find_path(x + 1, y)) // Down
            return true;
        if (find_path(x - 1, y)) // Up
            return true;
        if (find_path(x, y + 1)) // Right
            return true;
        if (find_path(x, y - 1)) // Left
            return true;

        // If none of the paths worked out, step back into the abyss of the maze
        maze[x][y] = PATH; // Unmark this position
        path_length--;
    }
    return false; // No path found; tread carefully!
}

int main() {
    printf("Initial Maze:\n");
    print_maze();

    // Initiate paranoia in the journey of escape
    if (find_path(1, 1)) {
        printf("Exit found in %d steps! Maze is conquered...\n", path_length);
    } else {
        printf("No exit found. The walls are closing in!\n");   
    }

    // Showcase what has been navigated through
    printf("Final Maze State:\n");
    print_maze();
    
    return 0;
}