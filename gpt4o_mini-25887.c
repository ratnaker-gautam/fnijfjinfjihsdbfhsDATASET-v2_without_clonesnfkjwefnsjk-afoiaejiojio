//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH];
bool visited[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x] = '#'; // fill the maze with walls
            visited[y][x] = false;
        }
    }

    for (int y = 1; y < HEIGHT - 1; y++) {
        for (int x = 1; x < WIDTH - 1; x++) {
            if (rand() % 4 == 0) {
                maze[y][x] = '.'; // randomly place paths
            }
        }
    }

    maze[1][1] = ' '; // starting point
    maze[HEIGHT - 2][WIDTH - 2] = ' '; // ending point
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

bool isValid(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && !visited[y][x] && (maze[y][x] == '.' || maze[y][x] == ' ');
}

void exploreMaze(int x, int y) {
    visited[y][x] = true; // mark this cell as visited

    // romantic dance of recursion
    int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
    for (int i = 0; i < 4; i++) {
        int dir = rand() % 4; // randomize direction

        int newX = x + directions[dir][0];
        int newY = y + directions[dir][1];

        if (isValid(newX, newY)) {
            maze[newY][newX] = ' '; // carve a path
            exploreMaze(newX, newY); // delve deeper into the maze
        }
    }
}

void generateMaze() {
    srand(time(0)); // seed for randomness
    initializeMaze();
    exploreMaze(1, 1); // start the exploration
}

void romanticAdventure(int startX, int startY, int endX, int endY) {
    printf("You start your adventure at the entrance of the maze (1,1) and your goal is to find the exit at (18,18)...\n");
    printMaze();
    printf("May your heart lead the way!\n");
}

int main() {
    generateMaze();
    romanticAdventure(1, 1, WIDTH - 2, HEIGHT - 2); // heart's desire to find the way through

    return 0;
}