//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10

char maze[HEIGHT][WIDTH] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', '#', ' ', ' ', ' ', '#', 'E', '#'},
    {'#', ' ', '#', '#', '#', ' ', '#', '#', '#', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', ' ', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', '#', ' ', ' ', '#', ' ', '#'},
    {'#', '#', '#', ' ', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', ' ', '#', '#', '#', ' ', ' ', '#', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

int visited[HEIGHT][WIDTH] = {0}; // Track visited nodes

typedef struct {
    int x;
    int y;
} Position;

void printMaze() {
    printf("\033[1;36m"); // Change text color to cyan
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 'S') {
                printf("\033[1;32m"); // Starting point: green
                putchar(maze[i][j]);
                printf("\033[1;36m"); // Reset to cyan
            } else if (maze[i][j] == 'E') {
                printf("\033[1;33m"); // Exit point: yellow
                putchar(maze[i][j]);
                printf("\033[1;36m"); // Reset to cyan
            } else {
                putchar(maze[i][j]);
            }
        }
        printf("\n");
    }
    printf("\033[0m"); // Reset text color
}

bool solveMaze(Position start, Position end) {
    if (start.x < 0 || start.x >= HEIGHT || start.y < 0 || start.y >= WIDTH) return false; // Out of bounds
    if (maze[start.x][start.y] == '#' || visited[start.x][start.y]) return false; // Wall or visited

    visited[start.x][start.y] = 1; // Mark as visited

    if (start.x == end.x && start.y == end.y) {
        return true; // Found the exit
    }

    // Move in all four possible directions
    Position moves[] = {
        {start.x + 1, start.y}, // Down
        {start.x - 1, start.y}, // Up
        {start.x, start.y + 1}, // Right
        {start.x, start.y - 1}  // Left
    };

    for (int i = 0; i < 4; i++) {
        if (solveMaze(moves[i], end)) {
            maze[start.x][start.y] = '*'; // Mark path
            return true;
        }
    }

    visited[start.x][start.y] = 0; // Unmark if no path found
    return false;
}

int main() {
    printf("\033[1;32m" "Welcome to the Cyber Maze Route Finder!" "\033[0m\n");
    printf("Your mission is to escape from the machine overlords...\n\n");

    // Define the start and end positions
    Position start = {1, 1}; // Starting point (S)
    Position end = {1, 8}; // Exit point (E)
    maze[start.x][start.y] = 'S'; // Set starting point

    printMaze(); // Print the maze

    if (solveMaze(start, end)) {
        printf("\n\033[1;35m" "You have successfully navigated the maze!" "\033[0m\n");
    } else {
        printf("\033[1;31m" "No path to escape found. The overlords have captured you..." "\033[0m\n");
    }

    return 0;
}