//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '
#define VISITED '.'

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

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

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void createMaze(int x, int y) {
    int i, j;
    int directions[4][2] = { {0, 2}, {2, 0}, {0, -2}, {-2, 0} };
    int randomIndex, tempX, tempY;

    // Shuffle directions
    for (i = 0; i < 4; i++) {
        int randIndex = rand() % (4 - i) + i;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[randIndex][0];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][0] = temp[0];
        directions[randIndex][1] = temp[1];
    }

    for (i = 0; i < 4; i++) {
        tempX = x + directions[i][0];
        tempY = y + directions[i][1];

        if (tempX > 0 && tempX < HEIGHT - 1 && tempY > 0 && tempY < WIDTH - 1 && maze[tempX][tempY] == PATH) {
            maze[tempX - (directions[i][0] / 2)][tempY - (directions[i][1] / 2)] = PATH;
            maze[tempX][tempY] = VISITED;
            createMaze(tempX, tempY);
        }
    }
}

int main() {
    srand(time(NULL));
    initializeMaze();
    maze[1][1] = VISITED; // Entry point
    createMaze(1, 1);
    maze[HEIGHT - 2][WIDTH - 2] = VISITED; // Exit point
    printMaze();

    // Example usage of various paths within the maze
    Position start = {1, 1};
    Position end = {HEIGHT - 2, WIDTH - 2};
    
    printf("The brave adventurer sets forth from (%d, %d) to (%d, %d)\n", 
           start.x, start.y, end.x, end.y);

    // Possible additional functionality to implement here:
    // 1. Pathfinding algorithm to display how to go from start to end.
    // 2. Additional maze features, like treasures or traps.

    return 0;
}