//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

char map[ROWS][COLS];
int playerRow = 0;
int playerCol = 0;
int score = 0;

void generateMap();
void printMap();
void movePlayer(int direction);
int checkWin();

int main() {
    srand(time(NULL));
    generateMap();
    printMap();

    while (1) {
        int choice;
        printf("Enter your move (w/a/s/d): ");
        scanf("%d", &choice);
        movePlayer(choice);
        printMap();

        if (checkWin()) {
            printf("Congratulations! You won with a score of %d!\n", score);
            break;
        }
    }

    return 0;
}

void generateMap() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }

    // Place player at starting position
    map[playerRow][playerCol] = '@';
}

void printMap() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void movePlayer(int direction) {
    int newRow, newCol;
    switch (direction) {
        case 0: // Up
            newRow = playerRow - 1;
            newCol = playerCol;
            break;
        case 1: // Down
            newRow = playerRow + 1;
            newCol = playerCol;
            break;
        case 2: // Left
            newRow = playerRow;
            newCol = playerCol - 1;
            break;
        case 3: // Right
            newRow = playerRow;
            newCol = playerCol + 1;
            break;
        default:
            return;
    }

    if (map[newRow][newCol] == '.') {
        map[playerRow][playerCol] = '.';
        map[newRow][newCol] = '@';
        playerRow = newRow;
        playerCol = newCol;
        score++;
    }
}

int checkWin() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (map[i][j]!= '.') {
                return 0;
            }
        }
    }
    return 1;
}