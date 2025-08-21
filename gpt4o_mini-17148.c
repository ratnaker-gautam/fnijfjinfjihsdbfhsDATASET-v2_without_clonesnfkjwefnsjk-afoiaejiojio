//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void initialize_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#';  // Wall
            } else {
                maze[y][x] = ' ';  // Path
            }
            visited[y][x] = 0; // Mark all cells as unvisited
        }
    }
}

void carve_path(int x, int y) {
    // Directions: left, right, up, down
    int dx[4] = { -2, 2, 0, 0 };
    int dy[4] = { 0, 0, -2, 2 };
    
    visited[y][x] = 1; // Mark cell as visited

    // Shuffle the directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp_x = dx[i];
        int temp_y = dy[i];
        dx[i] = dx[r];
        dy[i] = dy[r];
        dx[r] = temp_x;
        dy[r] = temp_y;
    }

    // Explore each direction
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        
        // Check if the new coordinates are valid
        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && !visited[ny][nx]) {
            maze[y + dy[i] / 2][x + dx[i] / 2] = ' ';  // Remove the wall between
            carve_path(nx, ny);
        }
    }
}

void display_maze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(maze[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    initialize_maze();
    
    // Start carving path from a random position
    carve_path(1, 1);

    // Display the generated maze
    display_maze();
    return 0;
}