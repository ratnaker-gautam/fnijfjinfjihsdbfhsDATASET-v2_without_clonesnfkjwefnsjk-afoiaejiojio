//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to roll a dice with n sides
int roll_dice(int n) {
    return rand_int(1, n);
}

// Function to simulate a game of dice with two players
void play_dice(int player1, int player2) {
    int player1_score = 0, player2_score = 0;
    int rounds = 0;

    while (player1_score == player2_score) {
        printf("Rolling dice for round %d:\n", ++rounds);
        int player1_roll = roll_dice(6);
        int player2_roll = roll_dice(6);

        printf("Player 1 rolled: %d\n", player1_roll);
        printf("Player 2 rolled: %d\n", player2_roll);

        if (player1_roll > player2_roll) {
            printf("Player 1 wins this round!\n");
            player1_score++;
        } else if (player2_roll > player1_roll) {
            printf("Player 2 wins this round!\n");
            player2_score++;
        } else {
            printf("It's a tie. Rolling again...\n");
        }
    }

    printf("\nGame over!\n");
    if (player1_score > player2_score) {
        printf("Player 1 wins with a score of %d to %d!\n", player1_score, player2_score);
    } else {
        printf("Player 2 wins with a score of %d to %d!\n", player2_score, player1_score);
    }
}

int main() {
    srand(time(NULL));

    int player1 = 1, player2 = 2;
    play_dice(player1, player2);

    return 0;
}