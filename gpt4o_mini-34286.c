//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

typedef enum { WALL, PATH, VISITED } cell_t;

cell_t maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }
}

void carvePassages(int x, int y) {
    int directions[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[r][0];
        directions[i][1] = directions[r][1];
        directions[r][0] = tempX;
        directions[r][1] = tempY;
    }
  
    for (int i = 0; i < 4; i++) {
        int dx = directions[i][0];
        int dy = directions[i][1];
        int nx = x + dx;
        int ny = y + dy;
    
        if (nx > 0 && nx < WIDTH-1 && ny > 0 && ny < HEIGHT-1 && maze[ny][nx] == PATH) {
            maze[y + dy / 2][x + dx / 2] = PATH;
            carvePassages(nx, ny);
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == WALL) {
                printf("#");
            } else if (maze[y][x] == PATH) {
                printf(" ");
            } else if (maze[y][x] == VISITED) {
                printf("."); // Visited cells for pathfinding visualization
            }
        }
        printf("\n");
    }
}

void markPath(int x, int y) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || maze[y][x] != PATH) {
        return;
    }

    maze[y][x] = VISITED;

    // Try moving in all four directions
    markPath(x + 1, y);
    markPath(x - 1, y);
    markPath(x, y + 1);
    markPath(x, y - 1);
}

int main() {
    srand(time(0));
  
    initializeMaze();
    carvePassages(1, 1); // Start carving from (1,1)
  
    printf("Generated Maze:\n");
    printMaze();
    
    // Starting pathfinding from the entrance
    markPath(1, 1); // Mark the path from the entrance

    printf("\nMaze with Visited Path:\n");
    printMaze();
  
    return 0;
}