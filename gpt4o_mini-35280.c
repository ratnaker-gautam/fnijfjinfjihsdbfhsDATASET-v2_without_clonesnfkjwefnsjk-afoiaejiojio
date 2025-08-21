//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

typedef struct {
    char *suit;
    char *rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

const char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
const char *ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
Card deck[DECK_SIZE];

void initializeDeck() {
    int index = 0;
    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 13; r++) {
            deck[index].rank = (char *)ranks[r];
            deck[index].suit = (char *)suits[s];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Player players[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
        players[i].score = 0; // Reset score for each player
    }
}

void printHand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s", player.hand[i].rank, player.hand[i].suit);
        if (i < HAND_SIZE - 1) printf(", ");
    }
    printf("\n");
}

int calculateScore(Player player) {
    // Simple scoring system: counts the number of Aces as score
    for (int i = 0; i < HAND_SIZE; i++) {
        if (strcmp(player.hand[i].rank, "A") == 0) {
            player.score++;
        }
    }
    return player.score;
}

void determineWinner(Player players[]) {
    if (players[0].score > players[1].score) {
        printf("Player 1 wins with a score of %d!\n", players[0].score);
    } else if (players[0].score < players[1].score) {
        printf("Player 2 wins with a score of %d!\n", players[1].score);
    } else {
        printf("It's a tie with both players scoring %d!\n", players[0].score);
    }
}

int main() {
    Player players[NUM_PLAYERS];
    initializeDeck();
    shuffleDeck();
    dealCards(players);
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d:\n", i + 1);
        printHand(players[i]);
        players[i].score = calculateScore(players[i]);
        printf("Score: %d\n\n", players[i].score);
    }
    
    determineWinner(players);
    
    return 0;
}