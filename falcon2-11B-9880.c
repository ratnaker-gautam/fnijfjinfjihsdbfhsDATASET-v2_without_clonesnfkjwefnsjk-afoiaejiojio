//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50
#define ALIVE 1
#define DEAD 0

int maze[MAX_ROWS][MAX_COLS] = {0};
int startX = 25;
int startY = 25;
int endX = 25;
int endY = 25;
int goalX = 25;
int goalY = 25;

void printMaze() {
    for(int i = 0; i < MAX_ROWS; i++) {
        for(int j = 0; j < MAX_COLS; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int row, int col) {
    if(row < 0 || row >= MAX_ROWS || col < 0 || col >= MAX_COLS) {
        return 0;
    }
    return 1;
}

void generateMaze() {
    int currentX = startX;
    int currentY = startY;
    int previousX = -1;
    int previousY = -1;

    for(int i = 0; i < MAX_ROWS; i++) {
        for(int j = 0; j < MAX_COLS; j++) {
            if(i == 0 || j == 0 || i == MAX_ROWS - 1 || j == MAX_COLS - 1) {
                maze[i][j] = ALIVE;
            } else if(maze[i-1][j] == DEAD && maze[i][j-1] == DEAD && maze[i+1][j] == DEAD && maze[i][j+1] == DEAD) {
                maze[i][j] = ALIVE;
            } else {
                maze[i][j] = DEAD;
            }
        }
    }
}

void printSolution() {
    int currentX = goalX;
    int currentY = goalY;
    int previousX = -1;
    int previousY = -1;

    printf("Solution:\n");
    for(int i = 0; i < MAX_ROWS; i++) {
        for(int j = 0; j < MAX_COLS; j++) {
            if(currentX == startX && currentY == startY) {
                printf("S ");
            } else if(currentX == endX && currentY == endY) {
                printf("E ");
            } else if(currentX == goalX && currentY == goalY) {
                printf("G ");
            } else if(currentX == previousX && currentY == previousY) {
                printf("* ");
            } else {
                printf(" ");
            }
            previousX = currentX;
            previousY = currentY;
            currentX = maze[i][j];
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generateMaze();
    printMaze();
    printf("Start: (%d, %d)\n", startX, startY);
    printf("End: (%d, %d)\n", endX, endY);
    printf("Goal: (%d, %d)\n", goalX, goalY);

    int solution[MAX_ROWS][MAX_COLS] = {0};

    for(int i = 0; i < MAX_ROWS; i++) {
        for(int j = 0; j < MAX_COLS; j++) {
            if(maze[i][j] == ALIVE) {
                solution[i][j] = 1;
            } else {
                solution[i][j] = 0;
            }
        }
    }

    int count = 0;
    while(count < 1000000) {
        int randomX = rand() % MAX_COLS;
        int randomY = rand() % MAX_ROWS;

        if(isValidMove(randomX, randomY) && solution[randomX][randomY] == 0) {
            solution[randomX][randomY] = 1;
            count++;
        }
    }

    printSolution();
    return 0;
}