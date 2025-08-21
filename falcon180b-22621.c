//Falcon-180B DATASET v1.0 Category: Table Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 3
#define COLS 3
#define SYMBOLS 5

void initBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = -1;
        }
    }
}

void drawBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWin(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    for (int j = 0; j < COLS; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return 1;
        }
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS] = {{-1, -1, -1}, {-1, -1, -1}, {-1, -1, -1}};
    int player = 1;
    int choice;
    int validChoice = 0;

    initBoard(board);

    while (!checkWin(board)) {
        printf("Player %d's turn\n", player);
        printf("Enter your choice (1-%d): ", SYMBOLS - 1);
        scanf("%d", &choice);

        if (choice >= 1 && choice <= SYMBOLS - 1) {
            validChoice = 1;

            for (int i = 0; i < ROWS; i++) {
                for (int j = 0; j < COLS; j++) {
                    if (board[i][j] == -1) {
                        board[i][j] = player;
                        player =!player;
                        break;
                    }
                }
            }
        } else {
            printf("Invalid choice, try again.\n");
        }
    }

    drawBoard(board);
    printf("Player %d wins!\n", player);

    return 0;
}