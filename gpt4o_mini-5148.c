//GPT-4o-mini DATASET v1.0 Category: Dice Roller ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FACES 6
#define MAX_ROLLS 10

void printRoll(int roll) {
    switch (roll) {
        case 1:
            printf("\033[0;31m⚀\033[0m"); // Red
            break;
        case 2:
            printf("\033[0;32m⚁\033[0m"); // Green
            break;
        case 3:
            printf("\033[0;33m⚂\033[0m"); // Yellow
            break;
        case 4:
            printf("\033[0;34m⚃\033[0m"); // Blue
            break;
        case 5:
            printf("\033[0;35m⚄\033[0m"); // Magenta
            break;
        case 6:
            printf("\033[0;36m⚅\033[0m"); // Cyan
            break;
        default:
            break;
    }
}

int rollDice() {
    return (rand() % NUM_FACES) + 1;
}

void displayWinner(int score1, int score2) {
    if (score1 > score2) {
        printf("\n\033[1;32mPlayer 1 wins with a score of %d versus %d!\033[0m\n", score1, score2);
    } else if (score2 > score1) {
        printf("\n\033[1;32mPlayer 2 wins with a score of %d versus %d!\033[0m\n", score2, score1);
    } else {
        printf("\n\033[1;33mIt's a tie! Both players scored %d!\033[0m\n", score1);
    }
}

void playGame() {
    int score1 = 0, score2 = 0;
    printf("\nWelcome to the Dueling Dice Game!\n");

    for (int i = 0; i < MAX_ROLLS; i++) {
        printf("\nRound %d:\n", i + 1);
        
        printf("Player 1 rolls: ");
        int roll1 = rollDice();
        printRoll(roll1);
        score1 += roll1;
        
        printf("\nPlayer 2 rolls: ");
        int roll2 = rollDice();
        printRoll(roll2);
        score2 += roll2;

        printf("\n");
    }

    displayWinner(score1, score2);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    playGame();
    
    printf("\nThanks for playing Dueling Dice!\n");
    return 0;
}