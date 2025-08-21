//Falcon-180B DATASET v1.0 Category: Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define NUM_MINES 5

typedef struct {
    int row;
    int col;
    char value;
} Cell;

void generateBoard(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].value = rand() % 2? '*' : '.';
        }
    }
    for (int i = 0; i < NUM_MINES; i++) {
        int x, y;
        do {
            x = rand() % BOARD_SIZE;
            y = rand() % BOARD_SIZE;
        } while (board[x][y].value == '*');
        board[x][y].value = '*';
    }
}

void printBoard(Cell board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j].value);
        }
        printf("\n");
    }
}

int main() {
    Cell board[BOARD_SIZE][BOARD_SIZE];
    generateBoard(board);
    printBoard(board);

    int x, y;
    printf("Enter a coordinate: ");
    scanf("%d %d", &x, &y);

    if (board[x][y].value == '*') {
        printf("You hit a mine. Game over.\n");
    } else {
        printf("You missed a mine.\n");
    }

    return 0;
}