//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIDES 6

int rollDice() {
    return rand() % SIDES + 1;
}

int main() {
    srand(time(NULL));

    int playerScore = 0;
    int computerScore = 0;

    printf("Welcome to the Post-Apocalyptic Dice Game!\n");

    while (playerScore!= 20 && computerScore!= 20) {
        printf("Your score: %d\n", playerScore);
        printf("Computer score: %d\n", computerScore);

        if (playerScore == 0) {
            printf("You lose!\n");
            break;
        }

        if (computerScore == 0) {
            printf("You win!\n");
            break;
        }

        printf("Rolling dice...\n");
        int roll = rollDice();

        if (roll == 1) {
            printf("You rolled a 1! You lose a point.\n");
            playerScore--;
        } else if (roll == SIDES) {
            printf("You rolled a %d! You gain a point.\n", roll);
            playerScore++;
        } else {
            printf("You rolled a %d.\n", roll);
        }

        printf("Computer's turn...\n");
        roll = rollDice();

        if (roll == 1) {
            printf("Computer rolled a 1! Computer loses a point.\n");
            computerScore--;
        } else if (roll == SIDES) {
            printf("Computer rolled a %d! Computer gains a point.\n", roll);
            computerScore++;
        } else {
            printf("Computer rolled a %d.\n", roll);
        }

        printf("\n");
    }

    return 0;
}