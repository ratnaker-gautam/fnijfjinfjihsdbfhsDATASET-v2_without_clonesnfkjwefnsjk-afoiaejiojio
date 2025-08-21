//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4
#define CARDS_IN_HAND 5

const char* suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char* ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[CARDS_IN_HAND];
} Player;

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int randIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealCards(Card deck[], Player players[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[i * CARDS_IN_HAND + j];
        }
    }
}

void printCard(Card card) {
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void printPlayerHand(Player player) {
    printf("Player's Caffeinated Hand:\n");
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printCard(player.hand[i]);
    }
    printf("\n");
}

void initializeDeck(Card deck[]) {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int rank = 0; rank < 13; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void announceWinner(int winnerIndex) {
    printf("🎉 Player %d wins with a royal flush of potatoes! 🥔🥳\n", winnerIndex + 1);
}

int main() {
    srand(time(NULL));
    Card deck[NUM_CARDS];
    Player players[NUM_PLAYERS];

    printf("Welcome to the Wild & Wacky Poker Game!\n");
    printf("Today we have %d players battling it out. May the best potato win!\n", NUM_PLAYERS);
    printf("Let’s shuffle the deck like it owes us money!\n");

    initializeDeck(deck);
    shuffleDeck(deck);
    
    printf("Dealing cards... Grab your fedoras and get ready!\n");
    dealCards(deck, players);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d, here are your glorious cards:\n", i + 1);
        printPlayerHand(players[i]);
    }

    // In our funny game, the first player to shout 'Potato!' wins!
    int winnerIndex = rand() % NUM_PLAYERS;
    announceWinner(winnerIndex);

    printf("Thank you for playing! Remember, winning isn't everything. But having fun is... unless you lose.\n");
    return 0;
}