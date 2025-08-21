//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10
#define MAX_TRIES 3

int main() {
    int i, j, tries, found, score = 0, flag = 0;
    int board[SIZE][SIZE];
    int player_board[SIZE][SIZE];
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            player_board[i][j] = -1;
        }
    }
    do {
        flag = 0;
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (player_board[i][j] == -1) {
                    if (board[i][j] == 1) {
                        player_board[i][j] = 1;
                        flag = 1;
                    } else {
                        player_board[i][j] = 0;
                    }
                }
            }
        }
        found = 0;
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (player_board[i][j]!= board[i][j]) {
                    found = 1;
                    break;
                }
            }
        }
        tries++;
        if (tries == MAX_TRIES) {
            printf("Game over! You lose.\n");
            for (i = 0; i < SIZE; i++) {
                for (j = 0; j < SIZE; j++) {
                    if (board[i][j] == 1) {
                        printf("X ");
                    } else {
                        printf("O ");
                    }
                }
                printf("\n");
            }
            exit(0);
        }
        if (!found) {
            printf("Congratulations! You win.\n");
            for (i = 0; i < SIZE; i++) {
                for (j = 0; j < SIZE; j++) {
                    if (player_board[i][j] == 1) {
                        printf("X ");
                    } else {
                        printf("O ");
                    }
                }
                printf("\n");
            }
            exit(0);
        }
    } while (flag == 0 && found == 0);
    return 0;
}