//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 80
#define NUM_MONSTERS 5
#define NUM_ITEMS 3

char map[MAX_ROWS][MAX_COLS];
int playerRow, playerCol;
int numMonsters, numItems;

void generateMap() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    playerRow = rand() % MAX_ROWS;
    playerCol = rand() % MAX_COLS;
    map[playerRow][playerCol] = '@';
}

void generateMonsters() {
    int i;
    for (i = 0; i < NUM_MONSTERS; i++) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        while (map[row][col]!= '.') {
            row = rand() % MAX_ROWS;
            col = rand() % MAX_COLS;
        }
        map[row][col] = 'M';
    }
}

void generateItems() {
    int i;
    for (i = 0; i < NUM_ITEMS; i++) {
        int row = rand() % MAX_ROWS;
        int col = rand() % MAX_COLS;
        while (map[row][col]!= '.') {
            row = rand() % MAX_ROWS;
            col = rand() % MAX_COLS;
        }
        map[row][col] = 'I';
    }
}

void printMap() {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generateMap();
    generateMonsters();
    generateItems();

    printMap();

    return 0;
}