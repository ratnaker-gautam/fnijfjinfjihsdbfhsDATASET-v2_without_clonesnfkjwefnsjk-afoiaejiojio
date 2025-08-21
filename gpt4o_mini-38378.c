//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *value;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int bet;
    int isFolded;
} Player;

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

// Function to create a deck of cards
void createDeck(Card *deck) {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = (char *)suits[i];
            deck[index].value = (char *)values[j];
            index++;
        }
    }
}

// Function to shuffle the deck
void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal cards to players
void dealCards(Card *deck, Player *player1, Player *player2) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player1->hand[i] = deck[i];
        player2->hand[i] = deck[i + HAND_SIZE];
    }
}

// Function to display a player's hand
void displayHand(Player *player) {
    printf("Player's hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player->hand[i].value, player->hand[i].suit);
    }
}

// Function to evaluate hand (placeholder)
int evaluateHand(Player *player) {
    // Simple evaluation: returns higher combined value (custom implementation needed)
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(player->hand[i].value, values[j]) == 0) {
                score += j + 2;
            }
        }
    }
    return score;
}

// Function to simulate a round
void playRound(Player *player1, Player *player2) {
    int currentBet = 0;
    for (int i = 0; i < 2; i++) {
        Player *currentPlayer = (i == 0) ? player1 : player2;

        printf("\nPlayer %d's turn\n", i + 1);
        displayHand(currentPlayer);

        char action[10];
        printf("Enter action (bet/fold/check): ");
        scanf("%s", action);

        if (strcmp(action, "bet") == 0) {
            int bet;
            printf("Enter bet amount: ");
            scanf("%d", &bet);
            currentPlayer->bet = bet;
            currentBet = (bet > currentBet) ? bet : currentBet;
        } else if (strcmp(action, "fold") == 0) {
            currentPlayer->isFolded = 1;
            printf("Player %d folded.\n", i + 1);
            break;
        } else {
            currentPlayer->bet = 0; // Check
        }
    }

    // Show results
    if (!player1->isFolded && !player2->isFolded) {
        printf("\nShowdown!\n");
        displayHand(player1);
        displayHand(player2);
        int score1 = evaluateHand(player1);
        int score2 = evaluateHand(player2);
        if (score1 > score2) {
            printf("Player 1 wins!\n");
        } else if (score2 > score1) {
            printf("Player 2 wins!\n");
        } else {
            printf("It's a tie!\n");
        }
    }
}

int main() {
    srand(time(NULL));
    Card deck[DECK_SIZE];
    createDeck(deck);
    shuffleDeck(deck);

    Player player1 = { .bet = 0, .isFolded = 0 };
    Player player2 = { .bet = 0, .isFolded = 0 };

    dealCards(deck, &player1, &player2);
    playRound(&player1, &player2);

    return 0;
}