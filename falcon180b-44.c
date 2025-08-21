//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

int main() {
    int board[ROWS][COLS];
    int choice, flag = 0, count = 0, player = 1;
    int x, y, value;
    srand(time(NULL));
    printf("Welcome to the Memory Game!\n");
    printf("Player 1, choose X or O: ");
    scanf("%d", &choice);
    while (choice!= 'X' && choice!= 'O') {
        printf("Invalid choice. Choose X or O: ");
        scanf("%d", &choice);
    }
    if (choice == 'X') {
        player = 2;
    }
    initBoard(board);
    while (flag == 0) {
        if (player % 2 == 1) {
            printf("Player 1's turn.\n");
        } else {
            printf("Player 2's turn.\n");
        }
        printf("Board:\n");
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
        x = 0;
        y = 0;
        while (x < ROWS && y < COLS && board[x][y] == -1) {
            x++;
            y++;
        }
        if (x >= ROWS || y >= COLS) {
            printf("No more moves left.\n");
            flag = 1;
        } else {
            printf("Enter row and column: ");
            scanf("%d%d", &x, &y);
            if (board[x][y]!= -1) {
                printf("Invalid move. Try again.\n");
            } else {
                board[x][y] = player;
                count++;
                if (count == 8) {
                    flag = 1;
                    printf("Player %d wins!\n", player);
                } else if (player % 2 == 1) {
                    player++;
                } else {
                    player++;
                }
            }
        }
    }
    return 0;
}

void initBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = -1;
        }
    }
}