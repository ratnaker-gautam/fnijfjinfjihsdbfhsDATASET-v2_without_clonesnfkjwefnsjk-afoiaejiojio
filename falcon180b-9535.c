//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 24
#define MAX_CARDS 1000

typedef struct {
    int row;
    int col;
    int value;
} Cell;

typedef struct {
    Cell cells[MAX_ROWS][MAX_COLS];
    int numRows;
    int numCols;
} Board;

void generateBoard(Board* board) {
    srand(time(NULL));
    int numRows = rand() % MAX_ROWS + 1;
    int numCols = rand() % MAX_COLS + 1;
    board->numRows = numRows;
    board->numCols = numCols;

    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numCols; j++) {
            board->cells[i][j].row = i;
            board->cells[i][j].col = j;
            board->cells[i][j].value = rand() % MAX_NUMBERS + 1;
        }
    }
}

void printBoard(Board* board) {
    for (int i = 0; i < board->numRows; i++) {
        for (int j = 0; j < board->numCols; j++) {
            printf("%d ", board->cells[i][j].value);
        }
        printf("\n");
    }
}

void generateCard(int* card, Board* board) {
    int row = rand() % board->numRows;
    int col = rand() % board->numCols;

    card[0] = row;
    card[1] = col;
    card[2] = board->cells[row][col].value;
}

int main() {
    Board board;
    generateBoard(&board);
    printBoard(&board);

    int card[3];
    generateCard(card, &board);
    printf("Card: (%d,%d) = %d\n", card[0], card[1], card[2]);

    return 0;
}