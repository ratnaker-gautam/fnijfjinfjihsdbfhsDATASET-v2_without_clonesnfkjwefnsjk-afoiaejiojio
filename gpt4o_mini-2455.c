//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef enum { WALL, PATH } Cell;

typedef struct {
    Cell cells[HEIGHT][WIDTH];
} Maze;

void initializeMaze(Maze* maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze->cells[y][x] = WALL;
        }
    }
}

void carvePath(Maze* maze, int x, int y) {
    maze->cells[y][x] = PATH;

    int directions[4][2] = {
        {0, 2},   // down
        {2, 0},   // right
        {0, -2},  // up
        {-2, 0}   // left
    };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % (i + 1); 
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = temp[0];
        directions[j][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][1];
        int newY = y + directions[i][0];
        
        if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && maze->cells[newY][newX] == WALL) {
            maze->cells[y + directions[i][0] / 2][x + directions[i][1] / 2] = PATH; // Carve the path
            carvePath(maze, newX, newY);
        }
    }
}

void generateMaze(Maze* maze) {
    srand(time(0));
    initializeMaze(maze);
    carvePath(maze, 1, 1); // Start carving from (1, 1)
}

void printMaze(const Maze* maze) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze->cells[y][x] == WALL) {
                printf("█");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Maze maze;
    generateMaze(&maze);
    printf("Generated Maze:\n");
    printMaze(&maze);
    return 0;
}