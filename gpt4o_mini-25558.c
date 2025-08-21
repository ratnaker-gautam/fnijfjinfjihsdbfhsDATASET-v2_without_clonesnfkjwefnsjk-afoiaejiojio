//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 2
#define BOARD_SIZE 5

typedef enum { HEARTS, DIAMONDS, CLUBS, SPADES } Suit;
typedef struct {
    int rank;
    Suit suit;
} Card;

void shuffleDeck(Card *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void initializeDeck(Card *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].rank = i % 13 + 1; // Ranks from 1-13
        deck[i].suit = i / 13; // Suits from 0-3
    }
}

void printCard(Card card) {
    const char *ranks[] = { "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" };
    const char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
    printf("%s of %s\n", ranks[card.rank - 1], suits[card.suit]);
}

void dealHands(Card *deck, Card player1[HAND_SIZE], Card player2[HAND_SIZE], Card board[BOARD_SIZE]) {
    player1[0] = deck[0];
    player1[1] = deck[1];
    player2[0] = deck[2];
    player2[1] = deck[3];
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = deck[4 + i];
    }
}

void printHand(const char *playerName, Card hand[HAND_SIZE], Card board[BOARD_SIZE]) {
    printf("%s's hand:\n", playerName);
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(hand[i]);
    }
    printf("Board Cards:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printCard(board[i]);
    }
}

int determineWinner(Card player1[HAND_SIZE], Card player2[HAND_SIZE], Card board[BOARD_SIZE]) {
    return rand() % 2; // Randomly choose a winner for simplicity
}

int main() {
    srand(time(NULL));
    Card deck[NUM_CARDS];
    Card player1[HAND_SIZE], player2[HAND_SIZE], board[BOARD_SIZE];

    initializeDeck(deck);
    shuffleDeck(deck);
    dealHands(deck, player1, player2, board);

    printHand("Player 1", player1, board);
    printHand("Player 2", player2, board);

    int winner = determineWinner(player1, player2, board);
    printf("Winner is Player %d!\n", winner + 1);

    return 0;
}