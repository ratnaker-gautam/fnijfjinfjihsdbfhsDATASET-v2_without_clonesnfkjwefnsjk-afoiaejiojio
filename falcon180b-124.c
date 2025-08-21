//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define ENTRANCE_ROOM 0
#define EXIT_ROOM 9

char map[ROWS][COLS];

void generateMap() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            map[i][j] = rand() % 2? '.' : '#';
        }
    }
    // Set entrance and exit rooms
    map[0][0] = '.';
    map[9][19] = '#';
}

void printMap() {
    int i, j;
    for (i = 0; i < ROWS; ++i) {
        for (j = 0; j < COLS; ++j) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generateMap();
    printMap();

    int playerRow = ENTRANCE_ROOM;
    int playerCol = 0;

    while (1) {
        system("clear");
        printMap();

        char move;
        printf("> ");
        scanf(" %c", &move);

        switch (move) {
            case 'w':
                if (playerRow > 0 && map[playerRow - 1][playerCol]!= '#') {
                    playerRow--;
                }
                break;
            case's':
                if (playerRow < ROWS - 1 && map[playerRow + 1][playerCol]!= '#') {
                    playerRow++;
                }
                break;
            case 'a':
                if (playerCol > 0 && map[playerRow][playerCol - 1]!= '#') {
                    playerCol--;
                }
                break;
            case 'd':
                if (playerCol < COLS - 1 && map[playerRow][playerCol + 1]!= '#') {
                    playerCol++;
                }
                break;
            default:
                printf("Invalid move.\n");
        }

        if (playerRow == EXIT_ROOM && playerCol == COLS - 1) {
            printf("You escaped the haunted house!\n");
            break;
        }
    }

    return 0;
}