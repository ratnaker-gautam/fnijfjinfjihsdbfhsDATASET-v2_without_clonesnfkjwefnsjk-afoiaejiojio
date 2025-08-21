//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 4
#define NUM_PAIRS 8

typedef struct {
    int x;
    int y;
} Coord;

typedef enum {
    COVERED,
    OPENED,
    MATCHED
} CardState;

typedef struct {
    CardState state;
    int value;
} Card;

Card board[BOARD_SIZE][BOARD_SIZE];
Coord matches[NUM_PAIRS][2];

void initBoard() {
    int i, j, k, l;
    int values[NUM_PAIRS * 2];
    srand(time(NULL));
    for (i = 0; i < NUM_PAIRS * 2; i++) {
        values[i] = i / 2 + 1;
    }
    for (i = 0; i < NUM_PAIRS * 2; i++) {
        j = rand() % (NUM_PAIRS * 2);
        k = values[i];
        values[i] = values[j];
        values[j] = k;
    }
    l = 0;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].state = COVERED;
            board[i][j].value = values[l++];
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j].state) {
                case COVERED:
                    printf("[] ");
                    break;
                case OPENED:
                    printf("%2d ", board[i][j].value);
                    break;
                case MATCHED:
                    printf("  ");
                    break;
            }
        }
        printf("\n");
    }
}

int openCard(int x, int y) {
    if (board[x][y].state == COVERED) {
        board[x][y].state = OPENED;
        return 1;
    }
    return 0;
}

int checkMatch(int x1, int y1, int x2, int y2) {
    if (board[x1][y1].value == board[x2][y2].value) {
        board[x1][y1].state = MATCHED;
        board[x2][y2].state = MATCHED;
        return 1;
    }
    return 0;
}

int isGameOver() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].state != MATCHED) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int x1, y1, x2, y2;
    int moves = 0;
    int matches = 0;
    initBoard();
    while (!isGameOver()) {
        printBoard();
        printf("Enter the coordinates of the first card (x y): ");
        scanf(" %d %d", &x1, &y1);
        if (openCard(x1, y1)) {
            moves++;
            printBoard();
            printf("Enter the coordinates of the second card (x y): ");
            scanf(" %d %d", &x2, &y2);
            if (openCard(x2, y2)) {
                moves++;
                if (checkMatch(x1, y1, x2, y2)) {
                    matches++;
                }
            }
        }
    }
    printBoard();
    printf("Congratulations! You won in %d moves with %d matches.\n", moves, matches);
    return 0;
}