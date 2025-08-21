//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define NUM_PAIRS 5
#define NUM_ATTEMPTS 3
#define DELAY 100000

void initBoard(char board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void shuffleBoard(char board[MAX_ROWS][MAX_COLS]) {
    int i, j, k;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            k = rand() % MAX_ROWS;
            while (board[k][j]!= '-') {
                k = rand() % MAX_ROWS;
            }
            board[k][j] = board[i][j];
            board[i][j] = '-';
        }
    }
}

int checkMatch(char board[MAX_ROWS][MAX_COLS], int row, int col) {
    if (board[row][col] == '-') {
        return 0;
    }
    if (board[row][col] == board[row][col + 1] ||
        board[row][col] == board[row + 1][col]) {
        return 1;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    char board[MAX_ROWS][MAX_COLS];
    int attempts = NUM_ATTEMPTS;
    int matches = 0;
    int matchIndex = 0;
    int row, col;

    initBoard(board);
    shuffleBoard(board);

    while (attempts > 0 && matches < NUM_PAIRS) {
        printBoard(board);
        printf("Attempts remaining: %d\n", attempts);
        scanf("%d %d", &row, &col);
        if (checkMatch(board, row, col)) {
            matches++;
            matchIndex++;
        } else {
            attempts--;
        }
        if (matches == NUM_PAIRS) {
            printf("Congratulations! You won in %d attempts.\n", attempts + 1);
            break;
        } else if (attempts == 0) {
            printf("Game over. You lose.\n");
            break;
        }
    }

    return 0;
}