//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4
#define NUM_HANDS 2

typedef enum Suit {HEARTS, DIAMONDS, CLUBS, SPADES} Suit;
typedef enum Rank {TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE} Rank;

typedef struct Card {
    Suit suit;
    Rank rank;
} Card;

typedef struct Player {
    char name[30];
    Card hand[NUM_HANDS];
} Player;

void initializeDeck(Card* deck) {
    int index = 0;
    for (int suit = HEARTS; suit <= SPADES; suit++) {
        for (int rank = TWO; rank <= ACE; rank++) {
            deck[index].suit = suit;
            deck[index].rank = rank;
            index++;
        }
    }
}

void shuffleDeck(Card* deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card* deck, Player* players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_HANDS; j++) {
            players[i].hand[j] = deck[i * NUM_HANDS + j];
        }
    }
}

void printCard(Card card) {
    const char* ranks[] = {"", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char* suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void printHand(Player player) {
    printf("%s's Hand:\n", player.name);
    for (int j = 0; j < NUM_HANDS; j++) {
        printCard(player.hand[j]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Card deck[NUM_CARDS];
    Player players[NUM_PLAYERS];

    // Names of players in a dreamlike array
    char* playerNames[NUM_PLAYERS] = {
        "The Whisperer",
        "The Clockwork Orange",
        "The Dancing Shadow",
        "The Mirror's Edge"
    };

    for (int i = 0; i < NUM_PLAYERS; i++) {
        strcpy(players[i].name, playerNames[i]);
    }

    initializeDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, players);

    // Absurdity unfolds as we unveil the hands
    printf("The surreal poker game has begun...\n\n");

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printHand(players[i]);
    }

    // The game takes a twist with a paradoxical betting round
    printf("In a game of chance, each player must bet... the unbettable!\n");

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("%s bets a whisper of dreams.\n", players[i].name);
    }
    
    printf("And suddenly, a rabbit hops onto the table.\n");
    printf("Now each player must draw one more card from what exists beyond the deck.\n");

    Card mysticalCard;
    mysticalCard.suit = (rand() % 4);
    mysticalCard.rank = (rand() % 13) + 2; // Ensure it is a proper rank

    printf("The rabbit nudges a card towards each player...\n");

    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].hand[NUM_HANDS] = mysticalCard; // Add a mystical card to their hand
        printf("%s now holds:\n", players[i].name);
        printCard(players[i].hand[NUM_HANDS]);
    }

    printf("As the players gaze at their cards, the sun melts into the horizon...\n");
    printf("A decision waits; will they fold and embrace oblivion, or raise to challenge the eternal?\n");

    return 0;
}