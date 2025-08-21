//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'

typedef struct {
    int x;
    int y;
} Point;

char maze[HEIGHT][WIDTH];
Point start, end;

void initializeMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL;
            } else {
                maze[i][j] = PATH;
            }
        }
    }
}

void addMazeWalls() {
    for (int i = 1; i < HEIGHT - 1; i += 2) {
        for (int j = 1; j < WIDTH - 1; j += 2) {
            if (i < HEIGHT - 2 && j < WIDTH - 2) {
                int randIndex = rand() % 4;
                switch (randIndex) {
                    case 0: // Up
                        maze[i - 1][j] = PATH; break;
                    case 1: // Down
                        maze[i + 1][j] = PATH; break;
                    case 2: // Left
                        maze[i][j - 1] = PATH; break;
                    case 3: // Right
                        maze[i][j + 1] = PATH; break;
                }
            }
        }
    }
}

void placeStartEnd() {
    start.x = rand() % (HEIGHT / 2) * 2 + 1;  // Odd index for start
    start.y = rand() % (WIDTH / 2) * 2 + 1;  // Odd index for start
    end.x = rand() % (HEIGHT / 2) * 2 + 1;    // Odd index for end
    end.y = rand() % (WIDTH / 2) * 2 + 1;      // Odd index for end
    
    // Ensure start and end are not on the same position
    while (start.x == end.x && start.y == end.y) {
        end.x = rand() % (HEIGHT / 2) * 2 + 1;   
        end.y = rand() % (WIDTH / 2) * 2 + 1;    
    }
    
    maze[start.x][start.y] = START; 
    maze[end.x][end.y] = END; 
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(maze[i][j]);
        }
        putchar('\n');
    }
}

void generateMaze() {
    initializeMaze();
    addMazeWalls();
    placeStartEnd();
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    return 0;
}