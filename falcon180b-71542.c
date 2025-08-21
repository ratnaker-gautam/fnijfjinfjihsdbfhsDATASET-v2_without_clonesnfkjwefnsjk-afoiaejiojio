//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char maze[ROWS][COLS];
int playerRow, playerCol;
int score;

void generateMaze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
    playerRow = rand() % ROWS;
    playerCol = rand() % COLS;
    while (maze[playerRow][playerCol]!= '.') {
        playerRow = rand() % ROWS;
        playerCol = rand() % COLS;
    }
    maze[playerRow][playerCol] = '@';
}

void drawMaze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void move(int dir) {
    int newRow, newCol;
    switch (dir) {
        case 0: // Up
            newRow = playerRow - 1;
            newCol = playerCol;
            break;
        case 1: // Right
            newRow = playerRow;
            newCol = playerCol + 1;
            break;
        case 2: // Down
            newRow = playerRow + 1;
            newCol = playerCol;
            break;
        case 3: // Left
            newRow = playerRow;
            newCol = playerCol - 1;
            break;
    }
    if (maze[newRow][newCol] == '.') {
        playerRow = newRow;
        playerCol = newCol;
    }
}

int main() {
    srand(time(NULL));
    generateMaze();
    drawMaze();

    int choice;
    while (1) {
        printf("Score: %d\n", score);
        printf("Press 0 to quit, or any other key to continue.\n");
        scanf("%d", &choice);
        if (choice == 0) {
            break;
        }
        move(choice);
        drawMaze();
    }

    return 0;
}