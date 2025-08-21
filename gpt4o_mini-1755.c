//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAZE_SIZE 10

char maze[MAZE_SIZE][MAZE_SIZE] = {
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', '#', ' ', ' ', ' ', '#', ' ', '#'},
    {'#', '#', ' ', '#', ' ', '#', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', ' ', '#', ' ', '#', ' ', '#', ' ', '#'},
    {'#', '#', ' ', '#', ' ', '#', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', '#', '#', '#', '#', ' ', '#'},
    {'#', ' ', '#', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};

int startX = 1, startY = 1; // Starting position
int endX = 8, endY = 8;    // Ending position
bool foundExit = false;

void printMaze() {
    system("clear"); // Clear the terminal (works on Linux)
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

bool navigate(int x, int y) {
    // Check for bounds and obstacles
    if (x < 0 || x >= MAZE_SIZE || y < 0 || y >= MAZE_SIZE || maze[x][y] == '#' || maze[x][y] == 'o') {
        return false;
    }

    // Mark the path
    if (x == endX && y == endY) {
        foundExit = true;
        return true;
    }

    maze[x][y] = 'o'; // Mark the position as part of the path
    // Print the maze to show progress
    printMaze();

    // Explore each direction: right, down, left, up
    if (navigate(x, y + 1) || navigate(x + 1, y) || navigate(x, y - 1) || navigate(x - 1, y)) {
        return true;
    }

    maze[x][y] = ' '; // Unmark the position, backtrack
    return false;
}

int main() {
    printf("Post-Apocalyptic Maze Route Finder\n");
    printf("You are trapped in a maze of despair...\n");
    printf("Find the exit before the ominous dust storms engulf you!\n\n");

    printMaze();
    
    if (navigate(startX, startY)) {
        printf("Congratulations, survivor! You've escaped the maze!\n");
    } else {
        printf("Alas, the maze claimed another lost soul... Search for solace in the wreckage...\n");
    }
    
    return 0;
}