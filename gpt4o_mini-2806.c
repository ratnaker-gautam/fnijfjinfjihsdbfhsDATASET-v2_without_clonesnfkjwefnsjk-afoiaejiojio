//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct {
    char *rank;
    char *suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int handValue;
} Player;

const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

// Function prototypes
void shuffleDeck(Card *deck);
void dealCards(Card *deck, Player *player);
void displayHand(Player player);
int calculateHandValue(Player player);
void determineWinner(Player player, Player computer);
void resetHand(Player *player);

int main() {
    srand(time(NULL));

    Card deck[DECK_SIZE];
    Player player, computer;
    
    // Create deck of cards
    for (int i = 0; i < 13; ++i) {
        for (int j = 0; j < 4; ++j) {
            deck[i*4 + j].rank = (char *)ranks[i];
            deck[i*4 + j].suit = (char *)suits[j];
        }
    }

    char playAgain;
    do {
        shuffleDeck(deck);
        dealCards(deck, &player);
        dealCards(deck, &computer);

        printf("Your hand:\n");
        displayHand(player);

        printf("\nComputer's hand:\n");
        displayHand(computer);

        // Calculate hand values
        player.handValue = calculateHandValue(player);
        computer.handValue = calculateHandValue(computer);

        determineWinner(player, computer);

        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &playAgain);

        resetHand(&player);
        resetHand(&computer);

    } while (playAgain == 'y');

    printf("Thanks for playing!\n");
    return 0;
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Card *deck, Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i] = deck[i];
    }
}

void displayHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
}

int calculateHandValue(Player player) {
    int value = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (player.hand[i].rank[0] >= '2' && player.hand[i].rank[0] <= '9') {
            value += player.hand[i].rank[0] - '0'; // convert char to int
        } else if (strcmp(player.hand[i].rank, "10") == 0) {
            value += 10;
        } else if (strcmp(player.hand[i].rank, "J") == 0) {
            value += 10;
        } else if (strcmp(player.hand[i].rank, "Q") == 0) {
            value += 10;
        } else if (strcmp(player.hand[i].rank, "K") == 0) {
            value += 10;
        } else if (strcmp(player.hand[i].rank, "A") == 0) {
            value += 11; // treat Ace as 11 for this simple game
        }
    }
    return value;
}

void determineWinner(Player player, Player computer) {
    printf("\nYour hand value: %d\n", player.handValue);
    printf("Computer's hand value: %d\n", computer.handValue);

    if (player.handValue > computer.handValue) {
        printf("You win!\n");
    } else if (player.handValue < computer.handValue) {
        printf("Computer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

void resetHand(Player *player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player->hand[i].rank = NULL;
        player->hand[i].suit = NULL;
    }
    player->handValue = 0;
}