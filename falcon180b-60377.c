//Falcon-180B DATASET v1.0 Category: Table Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MIN_VALUE 1
#define MAX_VALUE 100

int main() {
    int board[SIZE][SIZE] = {{0}};
    int player_score = 0, computer_score = 0;
    int turn = 0;
    int choice;

    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        }
    }

    while (turn < SIZE * SIZE) {
        system("clear");
        printf("Score: You - %d, Computer - %d\n", player_score, computer_score);
        printf("Board:\n");
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        if (turn % 2 == 0) {
            printf("Your turn. Enter your choice (row and column): ");
            scanf("%d %d", &choice, &choice);
            player_score += board[choice][0];
            board[choice][0] = 0;
            turn++;
        } else {
            int best_score = -9999;
            int best_i = 0, best_j = 0;

            for (int i = 0; i < SIZE; i++) {
                for (int j = 0; j < SIZE; j++) {
                    if (board[i][j] > best_score && board[i][j]!= 0) {
                        best_score = board[i][j];
                        best_i = i;
                        best_j = j;
                    }
                }
            }

            board[best_i][best_j] = 0;
            computer_score += best_score;
            turn++;
        }
    }

    if (player_score > computer_score) {
        printf("You win!\n");
    } else if (computer_score > player_score) {
        printf("Computer wins!\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}