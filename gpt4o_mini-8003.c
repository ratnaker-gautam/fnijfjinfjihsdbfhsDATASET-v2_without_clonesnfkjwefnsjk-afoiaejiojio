//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Position;

char maze[HEIGHT][WIDTH];
Position start, end;

void initializeMaze() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
        }
    }
}

void printMaze() {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generateMaze(int x, int y) {
    int direction[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = direction[i];
        direction[i] = direction[j];
        direction[j] = temp;
    }

    for (int i = 0; i < 4; ++i) {
        int dx = 0, dy = 0;
        switch (direction[i]) {
            case 0: dx = -2; break; // Up
            case 1: dx = 2; break;  // Down
            case 2: dy = -2; break; // Left
            case 3: dy = 2; break;  // Right
        }

        int nx = x + dx;
        int ny = y + dy;

        if (nx > 0 && ny > 0 && nx < WIDTH - 1 && ny < HEIGHT - 1 && maze[ny][nx] == PATH) {
            maze[y + dy / 2][x + dx / 2] = PATH; // Open the wall
            maze[ny][nx] = PATH; // Mark the new cell as part of the maze
            
            generateMaze(nx, ny); // Recur to continue the generation
        }
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    initializeMaze(); // Create initial walls and paths

    start.x = 1; // Set the starting position
    start.y = 1; 
    end.x = WIDTH - 2; // Set the ending position
    end.y = HEIGHT - 2;

    maze[start.y][start.x] = PATH; // Mark the start point
    maze[end.y][end.x] = PATH; // Mark the end point

    generateMaze(start.x, start.y); // Start generating the maze

    printMaze(); // Print the generated maze

    printf("Start Position: (%d, %d)\n", start.x, start.y);
    printf("End Position: (%d, %d)\n", end.x, end.y);

    return 0; // Exit the program!
}