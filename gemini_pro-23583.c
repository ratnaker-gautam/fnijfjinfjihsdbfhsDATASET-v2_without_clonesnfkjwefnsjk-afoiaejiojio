//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 10

typedef struct {
    int x;
    int y;
} Coordinate;

typedef struct {
    Coordinate start;
    Coordinate end;
} Maze;

Maze maze;
int visited[MAZE_SIZE][MAZE_SIZE];

void generateMaze();
void printMaze();
void solveMaze();

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    solveMaze();

    return 0;
}

void generateMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            visited[i][j] = 0;
        }
    }

    maze.start.x = rand() % MAZE_SIZE;
    maze.start.y = rand() % MAZE_SIZE;

    maze.end.x = rand() % MAZE_SIZE;
    maze.end.y = rand() % MAZE_SIZE;

    int currentX = maze.start.x;
    int currentY = maze.start.y;

    visited[currentX][currentY] = 1;

    while (currentX != maze.end.x || currentY != maze.end.y) {
        int directions[4] = {0, 1, 2, 3};
        for (int i = 0; i < 4; i++) {
            int index = rand() % (4 - i);
            int direction = directions[index];
            directions[index] = directions[4 - i - 1];
            directions[4 - i - 1] = direction;

            int newX = currentX;
            int newY = currentY;

            switch (direction) {
                case 0:
                    newY--;
                    break;
                case 1:
                    newX++;
                    break;
                case 2:
                    newY++;
                    break;
                case 3:
                    newX--;
                    break;
            }

            if (newX >= 0 && newX < MAZE_SIZE && newY >= 0 && newY < MAZE_SIZE && !visited[newX][newY]) {
                currentX = newX;
                currentY = newY;
                visited[currentX][currentY] = 1;
                break;
            }
        }
    }
}

void printMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (i == maze.start.x && j == maze.start.y) {
                printf("S");
            } else if (i == maze.end.x && j == maze.end.y) {
                printf("E");
            } else if (visited[i][j]) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void solveMaze() {
    int currentX = maze.start.x;
    int currentY = maze.start.y;

    while (currentX != maze.end.x || currentY != maze.end.y) {
        int directions[4] = {0, 1, 2, 3};
        for (int i = 0; i < 4; i++) {
            int index = rand() % (4 - i);
            int direction = directions[index];
            directions[index] = directions[4 - i - 1];
            directions[4 - i - 1] = direction;

            int newX = currentX;
            int newY = currentY;

            switch (direction) {
                case 0:
                    newY--;
                    break;
                case 1:
                    newX++;
                    break;
                case 2:
                    newY++;
                    break;
                case 3:
                    newX--;
                    break;
            }

            if (newX >= 0 && newX < MAZE_SIZE && newY >= 0 && newY < MAZE_SIZE && visited[newX][newY]) {
                currentX = newX;
                currentY = newY;
                break;
            }
        }
    }

    printf("Solved!\n");
}