//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define MATCH 1
#define MISMATCH -1
#define EMPTY 0

void init_board(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_match(char board[ROWS][COLS], int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS || board[row][col] == EMPTY) {
        return MISMATCH;
    }
    if (board[row][col] == MATCH) {
        return MATCH;
    }
    return EMPTY;
}

int main() {
    srand(time(NULL));
    char board[ROWS][COLS];
    int matches = 0;
    int score = 0;
    int moves = 0;
    int row, col;
    int choice;

    init_board(board);
    for (int i = 0; i < ROWS * COLS / 2; i++) {
        do {
            row = rand() % ROWS;
            col = rand() % COLS;
        } while (check_match(board, row, col)!= EMPTY);
        board[row][col] = MATCH;
    }

    while (score < ROWS * COLS / 2) {
        print_board(board);
        printf("Score: %d\n", score);
        printf("Moves: %d\n", moves);
        printf("Matches: %d\n", matches);
        printf("Choose a tile (row and column): ");
        scanf("%d%d", &row, &col);
        if (check_match(board, row, col) == MATCH) {
            matches++;
            score += 10;
        } else {
            moves++;
            if (moves % 2 == 0) {
                board[row][col] = EMPTY;
            } else {
                board[row][col] = MATCH;
            }
        }
    }

    printf("Congratulations! You won!\n");
    return 0;
}