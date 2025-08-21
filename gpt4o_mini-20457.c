//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position start;
    Position end;
} Maze;

char maze[HEIGHT][WIDTH];

void initializeMaze();
void generateMaze(int x, int y);
void printMaze();
void carvePath(int x, int y);
int isInBounds(int x, int y);
int isWall(int x, int y);
int canCarve(int x, int y);
void placeStartAndEnd(Maze* maze);

int main() {
    srand(time(NULL));
    initializeMaze();
    
    printf("Generating maze...\n");
    
    generateMaze(1, 1);
    Maze mazeStruct;
    placeStartAndEnd(&mazeStruct);
    
    printMaze();
    
    printf("Maze generated! Start: (%d, %d), End: (%d, %d)\n", 
           mazeStruct.start.x, mazeStruct.start.y, 
           mazeStruct.end.x, mazeStruct.end.y);
    
    return 0;
}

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

void generateMaze(int x, int y) {
    carvePath(x, y);
    
    int directions[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
    for (int i = 0; i < 4; i++) {
        int randIndex = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[randIndex][0];
        directions[i][1] = directions[randIndex][1];
        directions[randIndex][0] = tempX;
        directions[randIndex][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (isInBounds(newX, newY) && canCarve(newX, newY)) {
            carvePath(newX, newY);
            generateMaze(newX, newY);
        }
    }
}

void carvePath(int x, int y) {
    for (int i = y - 1; i <= y + 1; i++) {
        for (int j = x - 1; j <= x + 1; j++) {
            if (i == y && j == x) {
                maze[i][j] = PATH;
            } else if (maze[i][j] == WALL) {
                maze[i][j] = PATH;
            }
        }
    }
}

int isInBounds(int x, int y) {
    return x > 0 && x < WIDTH && y > 0 && y < HEIGHT;
}

int isWall(int x, int y) {
    return maze[y][x] == WALL;
}

int canCarve(int x, int y) {
    int wallCount = 0;
    
    if (isWall(x + 1, y)) wallCount++;
    if (isWall(x - 1, y)) wallCount++;
    if (isWall(x, y + 1)) wallCount++;
    if (isWall(x, y - 1)) wallCount++;
    
    return wallCount == 1; // Can carve if exactly one wall exists
}

void placeStartAndEnd(Maze* mazeStruct) {
    mazeStruct->start.x = 1;
    mazeStruct->start.y = 1;
    mazeStruct->end.x = WIDTH - 2;
    mazeStruct->end.y = HEIGHT - 2;
    
    maze[mazeStruct->start.y][mazeStruct->start.x] = 'S'; // Start
    maze[mazeStruct->end.y][mazeStruct->end.x] = 'E'; // End
}

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}