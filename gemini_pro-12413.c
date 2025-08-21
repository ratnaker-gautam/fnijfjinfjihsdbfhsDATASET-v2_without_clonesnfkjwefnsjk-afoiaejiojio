//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define BLACK 1
#define WHITE -1

int board[BOARD_SIZE][BOARD_SIZE];
int player = BLACK;

void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case BLACK:
                    printf("B");
                    break;
                case WHITE:
                    printf("W");
                    break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

int getMove(int player) {
    char input[3];
    while (1) {
        printf("Player %s, enter your move: ", player == BLACK ? "Black" : "White");
        scanf("%s", input);
        if (strlen(input) != 2 || !isalpha(input[0]) || !isdigit(input[1])) {
            printf("Invalid move. Please enter a valid move in the format 'a1'.\n");
        } else {
            int row = input[1] - '1';
            int col = input[0] - 'a';
            if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
                printf("Invalid move. The move must be within the bounds of the board.\n");
            } else {
                return row * BOARD_SIZE + col;
            }
        }
    }
}

int makeMove(int move) {
    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;
    if (board[row][col] == EMPTY) {
        board[row][col] = player;
        return 1;
    } else {
        return 0;
    }
}

int checkWinner() {
    int blackCount = 0;
    int whiteCount = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == BLACK) {
                blackCount++;
            } else if (board[i][j] == WHITE) {
                whiteCount++;
            }
        }
    }
    if (blackCount == 0) {
        return WHITE;
    } else if (whiteCount == 0) {
        return BLACK;
    } else {
        return EMPTY;
    }
}

int main() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    board[3][3] = BLACK;
    board[4][4] = BLACK;
    board[3][4] = WHITE;
    board[4][3] = WHITE;
    printBoard();
    while (1) {
        int move = getMove(player);
        if (makeMove(move)) {
            player = -player;
            printBoard();
            int winner = checkWinner();
            if (winner != EMPTY) {
                printf("Player %s wins!\n", winner == BLACK ? "Black" : "White");
                break;
            }
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
    return 0;
}