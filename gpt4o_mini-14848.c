//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4
#define MAX_PAIRS (SIZE * SIZE / 2)
#define EMPTY ' '

char board[SIZE][SIZE];
char hidden[SIZE][SIZE];
char icons[MAX_PAIRS] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};

void initializeBoard() {
    srand(time(NULL));
    memcpy(hidden, icons, MAX_PAIRS);
    int index = MAX_PAIRS - 1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i % 2 == 0 && j % 2 == 0 && index >= 0) {
                board[i][j] = icons[MAX_PAIRS - 1 - index];
                board[i + 1][j] = icons[MAX_PAIRS - 1 - index];
                index--;
            } else if (index < 0) {
                board[i][j] = EMPTY;
            }
        }
    }
}

void shuffleBoard() {
    char temp;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int r = rand() % SIZE;
            int c = rand() % SIZE;
            temp = board[i][j];
            board[i][j] = board[r][c];
            board[r][c] = temp;
        }
    }
}

void displayBoard() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY)
                printf("[ ] ");
            else
                printf("[%c] ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isGameWon() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY)
                return 0;
        }
    }
    return 1;
}

void reveal(int row, int col) {
    board[row][col] = hidden[row][col];
}

void hide(int row, int col) {
    board[row][col] = EMPTY;
}

int main() {
    int firstRow, firstCol, secondRow, secondCol;
    int pairsFound = 0;

    initializeBoard();
    shuffleBoard();

    while (!isGameWon()) {
        displayBoard();

        printf("Enter first card (row and column): ");
        scanf("%d %d", &firstRow, &firstCol);
        reveal(firstRow, firstCol);
        displayBoard();

        printf("Enter second card (row and column): ");
        scanf("%d %d", &secondRow, &secondCol);
        reveal(secondRow, secondCol);
        displayBoard();

        if (hidden[firstRow][firstCol] == hidden[secondRow][secondCol]) {
            printf("Match found!\n");
            pairsFound++;
        } else {
            printf("No match found, hiding cards...\n");
            sleep(2);
            hide(firstRow, firstCol);
            hide(secondRow, secondCol);
        }
    }
    
    printf("Congratulations! You've found all pairs!\n");
    return 0;
}