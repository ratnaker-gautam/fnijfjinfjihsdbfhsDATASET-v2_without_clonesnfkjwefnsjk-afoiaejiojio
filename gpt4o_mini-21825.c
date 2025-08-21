//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 5
#define NUM_RANKS 13
#define NUM_SUITS 4

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[NUM_CARDS];
    int bet;
} Player;

void initializeDeck(Card deck[NUM_RANKS * NUM_SUITS]) {
    int index = 0;
    for (int suit = 0; suit < NUM_SUITS; suit++) {
        for (int rank = 0; rank < NUM_RANKS; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffleDeck(Card deck[NUM_RANKS * NUM_SUITS]) {
    for (int i = 0; i < NUM_RANKS * NUM_SUITS; i++) {
        int j = rand() % (NUM_RANKS * NUM_SUITS);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card deck[NUM_RANKS * NUM_SUITS], Player *player) {
    for (int i = 0; i < NUM_CARDS; i++) {
        player->hand[i] = deck[i];
    }
}

void printCard(Card card) {
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void printHand(Player *player) {
    printf("Your Hand:\n");
    for (int i = 0; i < NUM_CARDS; i++) {
        printCard(player->hand[i]);
    }
    printf("Bet Amount: $%d\n", player->bet);
}

int main() {
    srand(time(NULL));
    
    Card deck[NUM_RANKS * NUM_SUITS];
    initializeDeck(deck);
    shuffleDeck(deck);

    Player player = {{0}, 0};
    
    printf("Welcome to the Poker Game!\n");
    printf("Enter your bet amount: $");
    
    while (scanf("%d", &player.bet) != 1 || player.bet <= 0) {
        printf("Invalid bet. Please enter a positive amount: $");
        while(getchar() != '\n');  // Clear the invalid input
    }

    dealCards(deck, &player);
    
    printHand(&player);
    
    // A simple hand evaluation could go here. For simplicity, we're just going to let the player 
    // know they win based on their bet.
    
    printf("Congratulations! You've played well!\n");
    printf("Your winnings are $%d.\n", player.bet * 2); // Just for a simple example of winnings
    printf("Thank you for playing!\n");

    return 0;
}