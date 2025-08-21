//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void printInstructions() {
    printf("Welcome to Dice Duel!\n");
    printf("Instructions:\n");
    printf("1. Two players will take turns rolling two dice.\n");
    printf("2. The player with the higher total wins the round.\n");
    printf("3. The game continues until a player chooses to quit.\n");
    printf("4. Good luck!\n");
}

int rollDice() {
    return (rand() % 6 + 1) + (rand() % 6 + 1);
}

void playGame() {
    int player1Score = 0;
    int player2Score = 0;
    int rounds = 0;
    char choice;

    printf("Let's start the game!\n");

    while (1) {
        rounds++;
        printf("\n=== Round %d ===\n", rounds);

        // Player 1's turn
        printf("Player 1, press Enter to roll the dice...");
        getchar(); // Wait for player input
        int player1Roll = rollDice();
        printf("Player 1 rolled: %d\n", player1Roll);
        
        // Player 2's turn
        printf("Player 2, press Enter to roll the dice...");
        getchar(); // Wait for player input
        int player2Roll = rollDice();
        printf("Player 2 rolled: %d\n", player2Roll);

        // Determine the winner of the round
        if (player1Roll > player2Roll) {
            printf("Player 1 wins this round!\n");
            player1Score++;
        } else if (player1Roll < player2Roll) {
            printf("Player 2 wins this round!\n");
            player2Score++;
        } else {
            printf("It's a tie this round!\n");
        }

        // Display current scores
        printf("Current Scores: Player 1: %d | Player 2: %d\n", player1Score, player2Score);
        
        // Ask players if they want to continue
        printf("Do you want to play another round? (y/n): ");
        choice = getchar();
        getchar(); // Consume newline character
        
        if (choice != 'y' && choice != 'Y') {
            printf("Thank you for playing Dice Duel!\n");
            break;
        }
    }
}

int main() {
    srand(time(0)); // Seed the random number generator
    printInstructions(); // Show instructions
    playGame(); // Start the game
    return 0;
}