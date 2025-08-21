//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2

typedef struct {
    int rank;
    char suit;
} Card;

typedef struct {
    Card *deck;
    int deckSize;
    int numPlayers;
    Card *playerHands[NUM_PLAYERS];
} Game;

void shuffleDeck(Card *deck, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Game *game) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        game->playerHands[i] = malloc(DECK_SIZE * sizeof(Card));
        memset(game->playerHands[i], 0, DECK_SIZE * sizeof(Card));
        for (int j = 0; j < DECK_SIZE; j++) {
            game->playerHands[i][j] = game->deck[j];
        }
    }
}

int compareCards(Card a, Card b) {
    if (a.rank == b.rank) {
        if (a.suit == 'S' && b.suit == 'H') {
            return 1;
        }
        if (a.suit == 'H' && b.suit == 'S') {
            return -1;
        }
        return 0;
    }
    return a.rank - b.rank;
}

int main() {
    Game game = {
       .deck = malloc(DECK_SIZE * sizeof(Card)),
       .deckSize = DECK_SIZE,
       .numPlayers = NUM_PLAYERS,
       .playerHands = malloc(NUM_PLAYERS * sizeof(Card *))
    };

    Card deck[DECK_SIZE];
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].suit = 'C';
        deck[i].rank = (i % 13) + 1;
    }
    shuffleDeck(deck, DECK_SIZE);

    game.deck = deck;
    dealCards(&game);

    int player1Score = 0;
    int player2Score = 0;

    while (game.deckSize > 0) {
        printf("Player 1: ");
        for (int i = 0; i < game.deckSize; i++) {
            printf("%c ", game.deck[i].suit);
        }
        printf("\n");
        printf("Player 2: ");
        for (int i = 0; i < game.deckSize; i++) {
            printf("%c ", game.deck[i].suit);
        }
        printf("\n");

        Card player1Card = game.deck[0];
        Card player2Card = game.deck[0];

        game.deckSize--;

        int winner = 0;
        if (player1Card.rank > player2Card.rank) {
            winner = 1;
        } else if (player1Card.rank < player2Card.rank) {
            winner = 2;
        } else {
            if (player1Card.suit == 'S' && player2Card.suit == 'H') {
                winner = 1;
            } else if (player1Card.suit == 'H' && player2Card.suit == 'S') {
                winner = 2;
            } else {
                winner = 0;
            }
        }

        if (winner == 1) {
            player1Score++;
            game.deckSize += DECK_SIZE;
            for (int i = 0; i < DECK_SIZE; i++) {
                game.deck[i] = game.deck[DECK_SIZE - i - 1];
            }
            game.deckSize = DECK_SIZE - 1;
            game.deck[game.deckSize] = player1Card;
        } else if (winner == 2) {
            player2Score++;
            game.deckSize += DECK_SIZE;
            for (int i = 0; i < DECK_SIZE; i++) {
                game.deck[i] = game.deck[DECK_SIZE - i - 1];
            }
            game.deckSize = DECK_SIZE - 1;
            game.deck[game.deckSize] = player2Card;
        } else {
            printf("Tie!\n");
        }
    }

    printf("Player 1 wins with a score of %d.\n", player1Score);
    printf("Player 2 wins with a score of %d.\n", player2Score);

    free(game.deck);
    for (int i = 0; i < NUM_PLAYERS; i++) {
        free(game.playerHands[i]);
    }
    free(game.playerHands);

    return 0;
}