//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BOARD_SIZE 10
#define NUM_PLAYERS 2

const char *challenges[] = {
    "Dance like a chicken for 10 seconds.",
    "Pretend you're a robot and say 'beep boop' 5 times.",
    "Imitate your favorite celebrity's signature move.",
    "Tell a cheesy joke and make everyone groan!",
    "Speak in an accent for the next round.",
    "Walk backwards until your next turn.",
    "Do 10 push-ups while reciting the alphabet.",
    "Sing 'Twinkle Twinkle Little Star' in a rap style.",
    "Balance a spoon on your nose for 5 seconds.",
    "Give a piggyback ride to someone on your team."
};

void printWelcomeMessage() {
    printf("Welcome to the Wacky Challenge Game!\n");
    printf("Complete hilarious tasks to win the coveted trophy of Weirdness!\n\n");
}

int rollDice() {
    return (rand() % 6) + 1; // roll a number between 1 and 6
}

void takeTurn(int playerIndex) {
    printf("\nPlayer %d's turn:\n", playerIndex + 1);
    int roll = rollDice();
    printf("You rolled a %d!\n", roll);
    
    // Move according to the dice rolled
    static int playerPositions[NUM_PLAYERS] = {0, 0}; // track player positions
    playerPositions[playerIndex] += roll;

    if (playerPositions[playerIndex] >= BOARD_SIZE) {
        playerPositions[playerIndex] = BOARD_SIZE; // max out at board size
    }

    printf("You are now on space %d!\n", playerPositions[playerIndex]);
    printf("Challenge: %s\n", challenges[playerPositions[playerIndex] - 1]);
}

void playGame() {
    int currentPlayer = 0;

    while (1) {
        takeTurn(currentPlayer);
        printf("End of Player %d's turn.\n", currentPlayer + 1);

        // Check if any player reached the end
        if (currentPlayer == 0) {
            printf("Switching to Player 2...\n");
            currentPlayer = 1;
        } else {
            printf("Switching to Player 1...\n");
            currentPlayer = 0;
        }

        // Optional: Add a silly exit point
        if (rand() % 20 == 0) { // random chance for the game to end
            printf("A mysterious force has ended the game! What a strange twist!\n");
            break;
        }
    }

    printf("Thanks for playing the Wacky Challenge Game!\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printWelcomeMessage();
    playGame();

    return 0;
}