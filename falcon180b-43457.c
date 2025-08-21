//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define ROWS 20
#define COLS 30
#define WALL '#'
#define PATH '.'
#define START 'S'
#define END 'E'
#define PLAYER '@'

char map[ROWS][COLS];
int playerRow, playerCol;
int startRow, startCol;
int endRow, endCol;

void generateMap() {
    srand(time(0));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2? WALL : PATH;
        }
    }
    startRow = rand() % ROWS;
    startCol = rand() % COLS;
    map[startRow][startCol] = START;
    endRow = rand() % ROWS;
    endCol = rand() % COLS;
    map[endRow][endCol] = END;
}

void printMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

bool checkWin() {
    return map[playerRow][playerCol] == END;
}

void movePlayer(int dir) {
    switch (dir) {
        case 0: // up
            if (playerRow > 0 && map[playerRow - 1][playerCol]!= WALL) {
                playerRow--;
            }
            break;
        case 1: // down
            if (playerRow < ROWS - 1 && map[playerRow + 1][playerCol]!= WALL) {
                playerRow++;
            }
            break;
        case 2: // left
            if (playerCol > 0 && map[playerRow][playerCol - 1]!= WALL) {
                playerCol--;
            }
            break;
        case 3: // right
            if (playerCol < COLS - 1 && map[playerRow][playerCol + 1]!= WALL) {
                playerCol++;
            }
            break;
    }
}

int main() {
    generateMap();
    printMap();
    playerRow = startRow;
    playerCol = startCol;

    while (!checkWin()) {
        printf("Player at (%d,%d)\n", playerRow, playerCol);
        printMap();
        int choice;
        scanf("%d", &choice);
        movePlayer(choice);
    }

    printf("Congratulations! You won!\n");
    return 0;
}