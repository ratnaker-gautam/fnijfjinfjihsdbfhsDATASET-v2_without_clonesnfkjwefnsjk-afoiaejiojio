//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // Wall
            } else {
                maze[y][x] = ' '; // Path
            }
        }
    }
    maze[1][1] = ' '; // Start Point
}

void carveMaze(int x, int y) {
    const int directions[4][2] = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} };
    int randomOrder[4] = { 0, 1, 2, 3 };
    
    // Shuffle the directions
    for (int i = 4 - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = randomOrder[i];
        randomOrder[i] = randomOrder[j];
        randomOrder[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = randomOrder[i];
        int nx = x + directions[dir][0] * 2;
        int ny = y + directions[dir][1] * 2;

        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == ' ') {
            maze[y + directions[dir][1]][x + directions[dir][0]] = ' '; // Carve path
            carveMaze(nx, ny); // Recursive call
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generator
    initializeMaze();
    carveMaze(1, 1); // Start carving from (1, 1)

    printMaze(); // Print the generated maze
    return 0;
}