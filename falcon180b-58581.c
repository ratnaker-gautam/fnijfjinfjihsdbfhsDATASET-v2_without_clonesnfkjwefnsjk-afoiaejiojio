//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <ctype.h>

#define ROWS 5
#define COLS 5

int map[ROWS][COLS];
int playerRow, playerCol;

void initMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2;
        }
    }
    playerRow = rand() % ROWS;
    playerCol = rand() % COLS;
    map[playerRow][playerCol] = 0;
}

void printMap() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (map[i][j] == 1) {
                printf("X ");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

bool move(int dir) {
    int newRow = playerRow;
    int newCol = playerCol;

    switch (dir) {
        case 'w':
            newRow--;
            break;
        case 'a':
            newCol--;
            break;
        case's':
            newRow++;
            break;
        case 'd':
            newCol++;
            break;
        default:
            return false;
    }

    if (newRow >= 0 && newRow < ROWS && newCol >= 0 && newCol < COLS && map[newRow][newCol] == 0) {
        playerRow = newRow;
        playerCol = newCol;
        map[playerRow][playerCol] = 0;
        return true;
    }

    return false;
}

int main() {
    srand(time(NULL));
    initMap();
    printMap();

    char input;
    while (true) {
        input = getchar();
        if (tolower(input) == 'q') {
            break;
        } else if (input == 'w' || input == 'a' || input =='s' || input == 'd') {
            move(input);
            printMap();
        }
    }

    return 0;
}