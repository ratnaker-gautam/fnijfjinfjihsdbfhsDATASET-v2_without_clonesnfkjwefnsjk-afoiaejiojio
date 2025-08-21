//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 5
#define DECK_SIZE 52
#define PLAYERS 2

typedef struct {
    char suit[9];
    char rank[3];
} Card;

typedef struct {
    char name[30];
    Card hand[MAX_CARDS];
    int handSize;
    int score;
} Player;

Card deck[DECK_SIZE];
int topCardIndex = 0;

void initializeDeck() {
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    int index = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            snprintf(deck[index].suit, sizeof(deck[index].suit), "%s", suits[i]);
            snprintf(deck[index].rank, sizeof(deck[index].rank), "%s", ranks[j]);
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

void dealCards(Player *player) {
    player->handSize = 2;
    for (int i = 0; i < player->handSize; i++) {
        player->hand[i] = deck[topCardIndex++];
    }
}

void printCard(Card card) {
    printf("%s of %s\n", card.rank, card.suit);
}

void printPlayerHand(Player player) {
    printf("%s's hand:\n", player.name);
    for (int i = 0; i < player.handSize; i++) {
        printCard(player.hand[i]);
    }
}

int evaluateScore(Player player) {
    // Simplified scoring just for example
    // Here we're simply using the first card's value as the score
    // In a real game, more complex evaluation would be needed
    if (strcmp(player.hand[0].rank, "A") == 0) {
        return 14;
    } else if (strcmp(player.hand[0].rank, "K") == 0) {
        return 13;
    } else if (strcmp(player.hand[0].rank, "Q") == 0) {
        return 12;
    } else if (strcmp(player.hand[0].rank, "J") == 0) {
        return 11;
    } else {
        return atoi(player.hand[0].rank);
    }
}

void determineWinner(Player players[PLAYERS]) {
    int highestScore = 0;
    Player *winner = NULL;

    for (int i = 0; i < PLAYERS; i++) {
        players[i].score = evaluateScore(players[i]);
        printf("%s's score: %d\n", players[i].name, players[i].score);
        if (players[i].score > highestScore) {
            highestScore = players[i].score;
            winner = &players[i];
        }
    }

    if (winner != NULL) {
        printf("The winner is %s!\n", winner->name);
    }
}

int main() {
    Player players[PLAYERS];
    
    // Initialize deck and shuffle
    initializeDeck();
    shuffleDeck();

    // Collect players' names
    for (int i = 0; i < PLAYERS; i++) {
        printf("Enter name for player %d: ", i + 1);
        fgets(players[i].name, sizeof(players[i].name), stdin);
        players[i].name[strcspn(players[i].name, "\n")] = 0; // Remove newline
    }

    // Deal cards
    for (int i = 0; i < PLAYERS; i++) {
        dealCards(&players[i]);
        printPlayerHand(players[i]);
    }

    // Determine winner
    determineWinner(players);

    return 0;
}