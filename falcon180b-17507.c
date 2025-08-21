//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MIN_VALUE 1
#define MAX_VALUE 100

int main() {
    int board[SIZE][SIZE];
    int player_score = 0;
    int computer_score = 0;
    int current_player = 1;
    int choice;
    int valid_move = 0;
    int i, j;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        }
    }

    while (1) {
        system("clear");
        printf("Player 1: %d\nComputer: %d\n", player_score, computer_score);
        printf("Board:\n");
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        valid_move = 0;

        while (!valid_move) {
            printf("\nPlayer %d's turn:\n", current_player);
            printf("Enter row and column: ");
            scanf("%d %d", &i, &j);

            if (i >= 0 && i < SIZE && j >= 0 && j < SIZE && board[i][j] > 0) {
                board[i][j] -= 1;
                player_score += board[i][j];
                valid_move = 1;
            } else {
                printf("Invalid move.\n");
            }
        }

        if (player_score == 0) {
            printf("\nComputer wins!\n");
            break;
        }

        current_player = (current_player == 1)? 2 : 1;

        while (computer_score < player_score && board[0][0] > 0) {
            i = rand() % SIZE;
            j = rand() % SIZE;

            if (board[i][j] > 0) {
                board[i][j] -= 1;
                computer_score += board[i][j];
            }
        }

        if (computer_score >= player_score) {
            printf("\nComputer wins!\n");
            break;
        }
    }

    return 0;
}