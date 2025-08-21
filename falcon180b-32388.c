//Falcon-180B DATASET v1.0 Category: Table Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int rollDice() {
    int dice = rand() % 6 + 1;
    printf("You rolled a %d!\n", dice);
    return dice;
}

int main() {
    srand(time(NULL));
    char playAgain = 'y';
    char player = 'X';
    int score = 0;
    int turns = 0;
    int choice;

    printf("Welcome to the C Table Game!\n");
    while (playAgain == 'y') {
        printf("\nPlayer %c's turn!\n", player);
        printf("Enter your choice:\n");
        printf("1. Roll the dice\n");
        printf("2. Place a bet\n");
        printf("3. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int diceRoll = rollDice();
                printf("You rolled a %d!\n", diceRoll);
                turns++;
                if (turns % 3 == 0) {
                    printf("You win a bonus round!\n");
                    score += rollDice();
                }
                break;
            case 2:
                printf("Enter your bet amount:\n");
                int betAmount;
                scanf("%d", &betAmount);
                printf("You bet %d points.\n", betAmount);
                score += rollDice() * betAmount;
                break;
            case 3:
                printf("\nThanks for playing! Your final score is %d.\n", score);
                playAgain = 'n';
                break;
            default:
                printf("Invalid choice.\n");
        }

        if (score >= 100) {
            printf("\nCongratulations! You won the game!\n");
            playAgain = 'n';
        }

        if (score <= 0) {
            printf("\nSorry, you lost the game.\n");
            playAgain = 'n';
        }

        if (choice == 1 || choice == 2) {
            player = (player == 'X')? 'O' : 'X';
        }
    }

    return 0;
}