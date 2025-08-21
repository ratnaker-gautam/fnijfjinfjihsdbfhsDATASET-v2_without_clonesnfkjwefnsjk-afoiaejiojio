//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define MAX_NAME_LEN 30

typedef struct {
    char rank;
    char suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int handSize;
} Player;

char suits[] = {'H', 'D', 'C', 'S'};
char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};

Card deck[DECK_SIZE];
int deckIndex = 0;

void initializeDeck() {
    deckIndex = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[deckIndex].suit = suits[i];
            deck[deckIndex].rank = ranks[j];
            deckIndex++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int randIndex = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealCard(Player *player, int index) {
    if (player->handSize < HAND_SIZE) {
        player->hand[player->handSize++] = deck[index];
    }
}

void printCard(Card card) {
    printf("%c%c ", card.rank, card.suit);
}

void printHand(Player *player) {
    for (int i = 0; i < player->handSize; i++) {
        printCard(player->hand[i]);
    }
    printf("\n");
}

int calculateHandValue(Player *player) {
    int value = 0;
    for (int i = 0; i < player->handSize; i++) {
        if (player->hand[i].rank >= '2' && player->hand[i].rank <= '9') {
            value += player->hand[i].rank - '0';
        } else if (player->hand[i].rank == 'T') {
            value += 10;
        } else if (player->hand[i].rank == 'J') {
            value += 11;
        } else if (player->hand[i].rank == 'Q') {
            value += 12;
        } else if (player->hand[i].rank == 'K') {
            value += 13;
        } else if (player->hand[i].rank == 'A') {
            value += 14;
        }
    }
    return value % 100;  // prevent overflow
}

void drawCard(Player *player, int cardIndex, int newCardIndex) {
    player->hand[cardIndex] = deck[newCardIndex];
}

int main() {
    srand(time(NULL));
    
    Player player = { .handSize = 0 };
    
    printf("Welcome to the Simple Poker Game!\n");

    initializeDeck();
    shuffleDeck();

    // Deal initial hand
    for (int i = 0; i < HAND_SIZE; i++) {
        dealCard(&player, i);
    }

    printf("Your hand: ");
    printHand(&player);

    // Allow player to exchange cards
    char choice[10];
    printf("Enter the indices of cards to exchange (0-4, separated by spaces). Use '-1' to end:\n");

    while (1) {
        fgets(choice, sizeof(choice), stdin);
        if (strcmp(choice, "-1\n") == 0) break;

        int index = 0;
        char *ptr = strtok(choice, " ");
        while (ptr != NULL && index < HAND_SIZE) {
            int cardIndex = atoi(ptr);
            if (cardIndex >= 0 && cardIndex < HAND_SIZE) {
                // Draw a new card from the deck
                drawCard(&player, cardIndex, HAND_SIZE + cardIndex);  // Draw from the next cards in deck
            }
            ptr = strtok(NULL, " ");
            index++;
        }
        printf("Your new hand: ");
        printHand(&player);
    }

    // Calculate hand value
    int handValue = calculateHandValue(&player);
    printf("Your hand value: %d\n", handValue);

    // Simulate dealer's hand
    Player dealer = { .handSize = 0 };
    for (int i = 0; i < HAND_SIZE; i++) {
        dealCard(&dealer, HAND_SIZE + i);  // Dealer draws cards from behind player
    }
    printf("Dealer's hand: ");
    printHand(&dealer);

    int dealerValue = calculateHandValue(&dealer);
    printf("Dealer's hand value: %d\n", dealerValue);

    if (handValue > dealerValue) {
        printf("You win!\n");
    } else if (handValue < dealerValue) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}