//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

int main() {
    int board[ROWS][COLS] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
    int player_score = 0, computer_score = 0;
    char player_move, computer_move;
    int flag = 0;

    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }

    do {
        system("clear");
        printf("Player's Score: %d\nComputer's Score: %d\n", player_score, computer_score);
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (board[i][j] == 1) {
                    printf("O ");
                } else {
                    printf("X ");
                }
            }
            printf("\n");
        }

        player_move = getchar();
        computer_move = rand() % 2 + '0';

        if (player_move == computer_move) {
            printf("It's a tie!\n");
        } else if ((player_move == '0' && computer_move == '1') || (player_move == '1' && computer_move == '0')) {
            printf("You win!\n");
            player_score++;
        } else {
            printf("You lose!\n");
            computer_score++;
        }

        if (player_score == 5 || computer_score == 5) {
            printf("Game over!\n");
            break;
        }

    } while (1);

    return 0;
}