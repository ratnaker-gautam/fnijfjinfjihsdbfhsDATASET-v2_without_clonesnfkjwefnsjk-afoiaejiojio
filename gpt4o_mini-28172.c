//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: futuristic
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

typedef struct {
    Position position;
    int visited;
} Cell;

Cell maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            maze[y][x].position.x = x;
            maze[y][x].position.y = y;
            maze[y][x].visited = 0;
        }
    }
}

void generateMaze(int x, int y) {
    maze[y][x].visited = 1;

    // Directions: Right, Down, Left, Up
    int directions[4][2] = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };

    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        int temp[2] = { directions[i][0], directions[i][1] };
        directions[i][0] = directions[randIndex][0];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][0] = temp[0];
        directions[randIndex][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0] * 2;
        int ny = y + directions[i][1] * 2;

        if (nx >= 0 && ny >= 0 && nx < WIDTH && ny < HEIGHT && !maze[ny][nx].visited) {
            maze[y + directions[i][1]][x + directions[i][0]].visited = 1;  
            generateMaze(nx, ny);
        }
    }
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x].visited)
                printf("%c", PATH);
            else
                printf("%c", WALL);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeMaze();
    generateMaze(1, 1); // Start at (1,1)
    printMaze();
    return 0;
}