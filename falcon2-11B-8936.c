//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[5][5];
    int numbers[25];
    int i, j, k, l;
    int bingo = 0;
    int number;

    srand(time(NULL));

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            board[i][j] = rand() % 25 + 1;
        }
    }

    printf("Bingo Board:\n");
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("\nNumbers called:\n");

    for (i = 0; i < 25; i++) {
        number = rand() % 25 + 1;
        while (number == board[0][0]) {
            number = rand() % 25 + 1;
        }
        board[0][0] = number;
        printf("%d ", number);
        if (bingo) {
            break;
        }
        for (j = 1; j < 5; j++) {
            if (board[0][j] == board[0][j - 1]) {
                number = rand() % 25 + 1;
                while (number == board[0][0]) {
                    number = rand() % 25 + 1;
                }
                board[0][j] = number;
                printf("%d ", number);
                if (bingo) {
                    break;
                }
            } else {
                break;
            }
        }
        for (j = 5; j < 10; j++) {
            if (board[0][j] == board[0][j - 5]) {
                number = rand() % 25 + 1;
                while (number == board[0][0]) {
                    number = rand() % 25 + 1;
                }
                board[0][j] = number;
                printf("%d ", number);
                if (bingo) {
                    break;
                }
            } else {
                break;
            }
        }
        for (j = 10; j < 15; j++) {
            if (board[0][j] == board[0][j - 10]) {
                number = rand() % 25 + 1;
                while (number == board[0][0]) {
                    number = rand() % 25 + 1;
                }
                board[0][j] = number;
                printf("%d ", number);
                if (bingo) {
                    break;
                }
            } else {
                break;
            }
        }
        for (j = 15; j < 20; j++) {
            if (board[0][j] == board[0][j - 15]) {
                number = rand() % 25 + 1;
                while (number == board[0][0]) {
                    number = rand() % 25 + 1;
                }
                board[0][j] = number;
                printf("%d ", number);
                if (bingo) {
                    break;
                }
            } else {
                break;
            }
        }
        for (j = 20; j < 25; j++) {
            if (board[0][j] == board[0][j - 20]) {
                number = rand() % 25 + 1;
                while (number == board[0][0]) {
                    number = rand() % 25 + 1;
                }
                board[0][j] = number;
                printf("%d ", number);
                if (bingo) {
                    break;
                }
            } else {
                break;
            }
        }
        printf("\n");
    }

    if (bingo) {
        printf("Player 1 wins with the numbers:\n");
        printf("%d ", board[0][0]);
        for (j = 1; j < 5; j++) {
            printf("%d ", board[0][j]);
        }
        for (j = 5; j < 10; j++) {
            printf("%d ", board[0][j]);
        }
        for (j = 10; j < 15; j++) {
            printf("%d ", board[0][j]);
        }
        for (j = 15; j < 20; j++) {
            printf("%d ", board[0][j]);
        }
        for (j = 20; j < 25; j++) {
            printf("%d ", board[0][j]);
        }
    }

    return 0;
}