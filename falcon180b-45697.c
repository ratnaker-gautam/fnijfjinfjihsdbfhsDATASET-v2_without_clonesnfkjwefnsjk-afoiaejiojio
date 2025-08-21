//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS];
int playerRow, playerCol;

void initMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    playerRow = rand() % ROWS;
    playerCol = rand() % COLS;
    map[playerRow][playerCol] = '@';
}

void printMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initMap();
    printMap();

    char input;
    while (1) {
        input = getchar();
        switch (input) {
            case 'w':
                if (playerRow > 0 && map[playerRow - 1][playerCol]!= '#') {
                    playerRow--;
                    map[playerRow][playerCol] = '@';
                    map[playerRow + 1][playerCol] = '.';
                }
                break;
            case's':
                if (playerRow < ROWS - 1 && map[playerRow + 1][playerCol]!= '#') {
                    playerRow++;
                    map[playerRow][playerCol] = '@';
                    map[playerRow - 1][playerCol] = '.';
                }
                break;
            case 'a':
                if (playerCol > 0 && map[playerRow][playerCol - 1]!= '#') {
                    playerCol--;
                    map[playerRow][playerCol] = '@';
                    map[playerRow][playerCol + 1] = '.';
                }
                break;
            case 'd':
                if (playerCol < COLS - 1 && map[playerRow][playerCol + 1]!= '#') {
                    playerCol++;
                    map[playerRow][playerCol] = '@';
                    map[playerRow][playerCol - 1] = '.';
                }
                break;
            default:
                continue;
        }
        printMap();
    }

    return 0;
}