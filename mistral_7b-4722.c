//MISTRAL-7B DATASET v1.0 Category: Poker Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 4
#define NUM_CARDS_PER_PLAYER 5
#define NUM_DECK_CARDS 52

typedef struct {
    int cards[NUM_CARDS_PER_PLAYER];
    int score;
} Player;

typedef struct {
    int rank;
    int suit;
} Card;

void initializeDeck(Card deck[NUM_DECK_CARDS]);
void shuffleDeck(Card deck[NUM_DECK_CARDS]);
void dealCards(Player players[NUM_PLAYERS], Card deck[NUM_DECK_CARDS]);
void determineWinner(Player players[NUM_PLAYERS]);

int main() {
    srand(time(NULL));

    Player players[NUM_PLAYERS];
    Card deck[NUM_DECK_CARDS];

    initializeDeck(deck);
    shuffleDeck(deck);
    dealCards(players, deck);
    determineWinner(players);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d:\n", i + 1);
        printf("Cards: ");
        for (int j = 0; j < NUM_CARDS_PER_PLAYER; j++) {
            printf("%d ", players[i].cards[j]);
        }
        printf("\nScore: %d\n", players[i].score);
    }

    return 0;
}

void initializeDeck(Card deck[NUM_DECK_CARDS]) {
    for (int i = 0; i < NUM_DECK_CARDS; i++) {
        deck[i].rank = i % 13 + 1;
        deck[i].suit = i / 13;
    }
}

void shuffleDeck(Card deck[NUM_DECK_CARDS]) {
    for (int i = NUM_DECK_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Player players[NUM_PLAYERS], Card deck[NUM_DECK_CARDS]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS_PER_PLAYER; j++) {
            players[i].cards[j] = deck[i * NUM_CARDS_PER_PLAYER + j].rank;
        }
        players[i].score = calculateScore(players[i].cards);
    }
}

int calculateScore(int cards[NUM_CARDS_PER_PLAYER]) {
    int score = 0;
    int aceCount = 0;

    for (int i = 0; i < NUM_CARDS_PER_PLAYER; i++) {
        switch (cards[i]) {
            case 1:
                score += 11;
                aceCount++;
                break;
            case 11:
                score += 10;
                aceCount++;
                break;
            case 12:
                score += 10;
                break;
            case 13:
                score += 10;
                break;
            default:
                score += cards[i];
                break;
        }
    }

    while (aceCount > 0 && score <= 21) {
        score += 11;
        aceCount--;
    }

    return score;
}

void determineWinner(Player players[NUM_PLAYERS]) {
    int maxScore = 0;
    int winningIndex = -1;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (players[i].score > maxScore) {
            maxScore = players[i].score;
            winningIndex = i;
        }
    }

    printf("The winner is Player %d with a score of %d.\n", winningIndex + 1, maxScore);
}