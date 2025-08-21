//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS];
int playerRow, playerCol;
int score = 0;
int gameOver = 0;

void initMap() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            map[i][j] = '#';
        }
    }
    map[0][0] = 'S';
    map[ROWS - 1][COLS - 1] = 'E';
}

void drawMap() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int dir) {
    int newRow, newCol;
    switch (dir) {
        case 0: // up
            newRow = playerRow - 1;
            newCol = playerCol;
            break;
        case 1: // down
            newRow = playerRow + 1;
            newCol = playerCol;
            break;
        case 2: // left
            newRow = playerRow;
            newCol = playerCol - 1;
            break;
        case 3: // right
            newRow = playerRow;
            newCol = playerCol + 1;
            break;
    }
    if (map[newRow][newCol]!= '#') {
        playerRow = newRow;
        playerCol = newCol;
    }
}

int main() {
    srand(time(NULL));
    initMap();
    int choice;
    while (!gameOver) {
        drawMap();
        printf("Score: %d\n", score);
        printf("Choose direction: ");
        scanf("%d", &choice);
        movePlayer(choice);
        if (map[playerRow][playerCol] == 'E') {
            gameOver = 1;
            score += rand() % 10 + 1;
        }
    }
    return 0;
}