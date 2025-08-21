//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int main() {
    int board[ROWS][COLS];
    int i, j, k, count = 0, player = 1;
    char playAgain;

    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }

    while (1) {
        system("clear");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (board[i][j] == 1) {
                    printf("O");
                } else {
                    printf("X");
                }
            }
            printf("\n");
        }

        if (player == 1) {
            printf("Player 1's turn\n");
        } else {
            printf("Player 2's turn\n");
        }

        scanf("%d %d", &i, &j);
        if (board[i - 1][j - 1]!= 0) {
            printf("Invalid move\n");
            continue;
        }

        board[i - 1][j - 1] = player;
        count++;

        if (count == 25) {
            printf("Game over! Player %d wins!\n", player);
            break;
        }

        player = (player == 1)? 2 : 1;
    }

    printf("Do you want to play again? (y/n): ");
    scanf(" %c", &playAgain);

    if (playAgain == 'y' || playAgain == 'Y') {
        main();
    } else {
        return 0;
    }
}