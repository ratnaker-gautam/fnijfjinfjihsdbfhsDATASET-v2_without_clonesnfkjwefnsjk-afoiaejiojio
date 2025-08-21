//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define SUITS 4
#define RANKS 13

const char *suitNames[SUITS] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *rankNames[RANKS] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

typedef struct {
    Card deck[DECK_SIZE];
    int top;
} Deck;

void initializeDeck(Deck *deck) {
    int index = 0;
    for (int suit = 0; suit < SUITS; suit++) {
        for (int rank = 0; rank < RANKS; rank++) {
            deck->deck[index].suit = suit;
            deck->deck[index].rank = rank;
            index++;
        }
    }
    deck->top = DECK_SIZE - 1;
}

void shuffleDeck(Deck *deck) {
    srand(time(NULL));
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck->deck[i];
        deck->deck[i] = deck->deck[j];
        deck->deck[j] = temp;
    }
}

Card drawCard(Deck *deck) {
    return deck->deck[deck->top--];
}

void displayCard(Card card) {
    printf("%s of %s", rankNames[card.rank], suitNames[card.suit]);
}

void displayHand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        displayCard(player.hand[i]);
        if (i < HAND_SIZE - 1) printf(", ");
    }
    printf("\n");
}

void dealInitialHand(Deck *deck, Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = drawCard(deck);
    }
}

int main() {
    Deck deck;
    Player player;

    initializeDeck(&deck);
    shuffleDeck(&deck);
    
    printf("Welcome to the Artful Poker Game!\n");
    printf("Dealing initial hands...\n\n");

    dealInitialHand(&deck, &player);
    
    displayHand(player);

    printf("\nDrawing a new card...\n");
    Card newCard = drawCard(&deck);
    
    printf("You drew: ");
    displayCard(newCard);
    printf("\n");

    printf("\nAdding the new card to your hand...\n");
    player.hand[0] = newCard; // Replace the first card for simplicity

    printf("\nYour new hand is:\n");
    displayHand(player);

    printf("\nGame Over! Thank you for playing.\n");
    return 0;
}