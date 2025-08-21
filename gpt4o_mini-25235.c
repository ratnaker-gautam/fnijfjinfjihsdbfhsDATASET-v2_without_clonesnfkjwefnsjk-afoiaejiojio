//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

// Directions are defined to navigate the grid
int dx[] = {1, 0, -1, 0};
int dy[] = {0, 1, 0, -1};

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    // Fill the maze with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';
        }
    }
}

void carve(int x, int y) {
    maze[y][x] = ' '; // Set the current cell as a passage

    // Array to hold the four directions
    int dirs[4] = {0, 1, 2, 3};

    // Shuffle directions for randomness
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = dirs[i];
        dirs[i] = dirs[r];
        dirs[r] = temp;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[dirs[i]] * 2;
        int ny = y + dy[dirs[i]] * 2;

        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == '#') {
            maze[y + dy[dirs[i]]][x + dx[dirs[i]]] = ' '; // Carve between cells
            carve(nx, ny); // Recur to the next cell
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    initializeMaze(); // Initialize the maze with walls
    carve(1, 1); // Start carving from the initial position

    printMaze(); // Print the generated maze

    return 0;
}