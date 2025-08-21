//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: secure
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 5
#define PATH ' '
#define WALL '#'
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Position;

char maze[MAZE_SIZE][MAZE_SIZE] = {
    {WALL, WALL, WALL, WALL, WALL},
    {WALL, START, PATH, PATH, WALL},
    {WALL, WALL, WALL, PATH, WALL},
    {WALL, PATH, PATH, END, WALL},
    {WALL, WALL, WALL, WALL, WALL}
};

int visited[MAZE_SIZE][MAZE_SIZE] = {0};

int is_safe(int x, int y) {
    // Check if the next position is within the maze boundaries and not a wall
    return (x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && 
           (maze[x][y] == PATH || maze[x][y] == END) && !visited[x][y]);
}

int find_route(Position current) {
    // Mark the current position as visited
    visited[current.x][current.y] = 1;

    // Check if current position is the end
    if (maze[current.x][current.y] == END) {
        return 1;
    }

    // Define possible movements (up, down, left, right)
    Position movements[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int i = 0; i < 4; i++) {
        int new_x = current.x + movements[i].x;
        int new_y = current.y + movements[i].y;

        if (is_safe(new_x, new_y)) {
            if (find_route((Position){new_x, new_y})) {
                return 1; // If found path, return successful
            }
        }
    }

    // Backtrack: unmark this position
    visited[current.x][current.y] = 0;
    return 0; // No route found
}

void print_maze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (visited[i][j]) {
                printf("* "); // Mark visited path
            } else {
                printf("%c ", maze[i][j]);
            }
        }
        printf("\n");
    }
}

Position find_start() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (maze[i][j] == START) {
                return (Position){i, j};
            }
        }
    }
    return (Position){-1, -1}; // Return an invalid position if not found
}

int main() {
    Position start = find_start();
    if (start.x == -1) {
        printf("Start position not found in the maze.\n");
        return -1;
    }

    printf("Initial Maze:\n");
    print_maze(); // Print the initial maze

    if (find_route(start)) {
        printf("\nPath found to the endpoint:\n");
    } else {
        printf("\nNo path found to the endpoint.\n");
        return -1;
    }

    print_maze(); // Print the maze with the visited path
    return 0;
}