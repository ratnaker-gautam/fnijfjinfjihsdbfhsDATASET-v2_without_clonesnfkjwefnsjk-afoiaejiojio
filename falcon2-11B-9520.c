//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to deal a card to a player
void dealCard(int playerId, int deck[], int deckSize) {
    int card;
    int randomNumber;
    randomNumber = rand() % deckSize;
    card = deck[randomNumber];
    deck[randomNumber] = -1;
    printf("Player %d received a card: %d\n", playerId, card);
}

// Function to play the game
int playGame(int numPlayers, int deck[], int deckSize) {
    bool gameOver = false;
    int playerScores[numPlayers];
    int currentPlayer = 0;
    int cards[numPlayers];

    printf("Game started!\n");

    // Deal the cards to the players
    for (int i = 0; i < numPlayers; i++) {
        cards[i] = 0;
        dealCard(i, deck, deckSize);
    }

    // Play the game
    while (!gameOver) {
        // Print the current player's score
        printf("Player %d's score: %d\n", currentPlayer, playerScores[currentPlayer]);

        // Play the game
        while (cards[currentPlayer] < 5) {
            printf("Player %d, please choose a card: ", currentPlayer);
            int card;
            scanf("%d", &card);
            cards[currentPlayer] += card;
        }

        // End the game if the player has 5 cards
        if (cards[currentPlayer] == 5) {
            printf("Player %d wins!\n", currentPlayer);
            gameOver = true;
        }

        // Switch to the next player
        currentPlayer++;
        if (currentPlayer == numPlayers) {
            currentPlayer = 0;
        }
    }

    return 0;
}

int main() {
    int deck[52];
    int deckSize = 52;
    int numPlayers = 2;

    // Initialize the deck
    for (int i = 0; i < deckSize; i++) {
        deck[i] = i + 1;
    }

    // Shuffle the deck
    for (int i = deckSize - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Play the game
    int result = playGame(numPlayers, deck, deckSize);
    return result;
}