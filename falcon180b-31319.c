//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 2
#define NUM_SIDES 6

int rollDice(void) {
    int dice[NUM_DICE];
    srand(time(NULL));

    for (int i = 0; i < NUM_DICE; i++) {
        dice[i] = rand() % NUM_SIDES + 1;
    }

    return dice[0] + dice[1];
}

int main() {
    int player1Score = 0;
    int player2Score = 0;
    int rounds = 0;

    printf("Welcome to the game of love!\n");
    printf("In this game, two players take turns rolling two dice.\n");
    printf("The first player to reach a score of 100 wins.\n");
    printf("Press enter to begin.\n");
    getchar();

    while (player1Score < 100 && player2Score < 100) {
        rounds++;

        printf("Round %d:\n", rounds);
        printf("Player 1's turn:\n");
        player1Score += rollDice();
        printf("Player 1's score: %d\n", player1Score);

        if (player1Score >= 100) {
            printf("Player 1 wins the game of love!\n");
            break;
        }

        printf("Player 2's turn:\n");
        player2Score += rollDice();
        printf("Player 2's score: %d\n", player2Score);

        if (player2Score >= 100) {
            printf("Player 2 wins the game of love!\n");
            break;
        }
    }

    return 0;
}