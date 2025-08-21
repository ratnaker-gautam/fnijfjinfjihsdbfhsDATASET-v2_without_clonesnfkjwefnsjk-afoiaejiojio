//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define CARDS_IN_DECK 52
#define PLAYERS 2
#define HAND_SIZE 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char *card;
    int value;
} Card;

Card deck[CARDS_IN_DECK];
Card players[PLAYERS][HAND_SIZE];

void createDeck() {
    int index = 0;

    for(int suit = 0; suit < 4; suit++) {
        for(int rank = 0; rank < 13; rank++) {
            deck[index].card = malloc(20 * sizeof(char));
            sprintf(deck[index].card, "%s of %s", ranks[rank], suits[suit]);
            deck[index].value = rank + 2;  // Give the cards some values
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL)); // Random seed, or you might get a full house of ducks!
    for (int i = CARDS_IN_DECK - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards() {
    for(int player = 0; player < PLAYERS; player++) {
        printf("Dealing cards to Player %d...\n", player + 1);
        for(int card = 0; card < HAND_SIZE; card++) {
            players[player][card] = deck[player * HAND_SIZE + card];
            printf("Player %d received: %s\n", player + 1, players[player][card].card);
        }
        printf("Player %d is now ready to lose!\n", player + 1);
    }
}

void cleanupDeck() {
    for(int i = 0; i < CARDS_IN_DECK; i++) {
        free(deck[i].card);
    }
}

void whoWins() {
    // Determine the winner by comparing the highest cards
    int winningPlayer = 0;
    int highestCardValue = 0;

    for(int player = 0; player < PLAYERS; player++) {
        int playerHighest = 0;
        for(int card = 0; card < HAND_SIZE; card++) {
            if (players[player][card].value > playerHighest) {
                playerHighest = players[player][card].value;
            }
        }

        printf("Player %d's highest card value is: %d\n", player + 1, playerHighest);

        if (playerHighest > highestCardValue) {
            highestCardValue = playerHighest;
            winningPlayer = player;
        }
    }

    printf("Winning Player: Player %d - They obviously cheated!\n", winningPlayer + 1);
}

int main() {
    printf("Welcome to the Ridiculously Silly Poker Game!\n");

    createDeck();
    shuffleDeck();
    dealCards();
    whoWins();
    cleanupDeck();

    printf("Thanks for playing! Remember: In poker, bluffing is a strategy, unless you're just bad at the game!\n");
    return 0;
}