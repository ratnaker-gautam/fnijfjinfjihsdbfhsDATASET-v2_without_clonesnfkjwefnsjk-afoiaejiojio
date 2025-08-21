//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define DICE_SIDES 6
#define DICE_NUM 2

int roll_dice(void) {
    int result = 0;
    for (int i = 0; i < DICE_NUM; i++) {
        result += rand() % DICE_SIDES + 1;
    }
    return result;
}

int main(void) {
    srand(time(NULL));

    int player1_score = 0, player2_score = 0;
    int round_winner = 0;

    while (player1_score < 100 && player2_score < 100) {
        printf("Player 1 score: %d\n", player1_score);
        printf("Player 2 score: %d\n", player2_score);

        if (player1_score >= 50 && player2_score < 50) {
            printf("Player 1 wins the round!\n");
            player1_score += 5;
        } else if (player2_score >= 50 && player1_score < 50) {
            printf("Player 2 wins the round!\n");
            player2_score += 5;
        } else {
            printf("Tie! Rolling dice...\n");
            int dice_result = roll_dice();
            if (dice_result % 2 == 0) {
                printf("Player 1 wins the round!\n");
                player1_score += 5;
            } else {
                printf("Player 2 wins the round!\n");
                player2_score += 5;
            }
        }
    }

    if (player1_score >= 100) {
        printf("Player 1 wins the game!\n");
    } else if (player2_score >= 100) {
        printf("Player 2 wins the game!\n");
    } else {
        printf("Tie game.\n");
    }

    return 0;
}