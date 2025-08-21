//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

void initBoard(char board[][SIZE], char value) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = value;
        }
    }
}

void printBoard(char board[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkBoard(char board[][SIZE]) {
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j]!= 'X' && board[i][j]!= 'O') {
                count++;
            }
        }
    }
    return count;
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    initBoard(board, '*');
    int player = 1;
    int moves = 0;
    while (1) {
        system("clear");
        printf("Player %d's turn\n", player);
        printBoard(board);
        int row, col;
        if (player == 1) {
            row = rand() % SIZE;
            col = rand() % SIZE;
            board[row][col] = 'X';
            player++;
        } else {
            while (1) {
                printf("Enter row and column: ");
                scanf("%d %d", &row, &col);
                if (board[row][col] == '*') {
                    board[row][col] = 'O';
                    moves++;
                    if (moves == 8) {
                        printf("Player %d wins!\n", player);
                        break;
                    } else if (checkBoard(board) == 0) {
                        printf("It's a tie!\n");
                        break;
                    }
                    player++;
                } else {
                    printf("Invalid move. Try again.\n");
                }
            }
        }
    }
    return 0;
}