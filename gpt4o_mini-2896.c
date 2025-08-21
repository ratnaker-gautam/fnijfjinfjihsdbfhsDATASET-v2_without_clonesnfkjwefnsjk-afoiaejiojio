//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef struct {
    int x, y;
} Point;

char maze[HEIGHT][WIDTH];
int visited[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#'; // wall
            } else {
                maze[y][x] = ' '; // open space
            }
            visited[y][x] = 0; // mark all cells as unvisited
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

void carve(int x, int y) {
    visited[y][x] = 1; // mark cell as visited

    // Directions: up(0), down(1), left(2), right(3)
    Point directions[] = { {0, -1}, {0, 1}, {-1, 0}, {1, 0} };
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        Point temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i].x * 2;
        int ny = y + directions[i].y * 2;
        
        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && !visited[ny][nx]) {
            maze[y + directions[i].y][x + directions[i].x] = ' ';
            carve(nx, ny);
        }
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    initializeMaze();
    
    // Start carving the maze from the first cell
    carve(1, 1);
    
    // Print the generated maze
    printMaze();
    
    // Suggest to users to find their way out
    printf("Find your way out of the maze!\n");

    return 0;
}