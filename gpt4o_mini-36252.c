//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define PLAYER_COUNT 2
#define HAND_SIZE 5

const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

typedef struct Card {
    char rank[3];
    char suit[10];
} Card;

typedef struct Player {
    Card hand[HAND_SIZE];
    int score;
} Player;

Card deck[DECK_SIZE];
int currentDeckIndex = 0;

void initializeDeck() {
    int index = 0;
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            deck[index].suit[0] = '\0';
            deck[index].rank[0] = '\0';
            sprintf(deck[index].rank, "%s", ranks[i]);
            sprintf(deck[index].suit, "%s", suits[j]);
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
    currentDeckIndex = 0;
}

Card dealCard() {
    return deck[currentDeckIndex++];
}

void printHand(Player player) {
    printf("Hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s", player.hand[i].rank, player.hand[i].suit);
        if (i < HAND_SIZE - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void playRound(Player players[]) {
    // Deal cards
    for (int i = 0; i < PLAYER_COUNT; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = dealCard();
        }
    }

    // Show hands
    for (int i = 0; i < PLAYER_COUNT; i++) {
        printf("Player %d's ", i + 1);
        printHand(players[i]);
    }

    // Simple scoring: sum of ranks
    for (int i = 0; i < PLAYER_COUNT; i++) {
        players[i].score = 0;
        for (int j = 0; j < HAND_SIZE; j++) {
            int rankValue = (deck[currentDeckIndex - HAND_SIZE + j].rank[0] - '0') - 1;
            if (rankValue < 0) rankValue = 10 + (deck[currentDeckIndex - HAND_SIZE + j].rank[0] - 'A');
            players[i].score += rankValue;
        }
        printf("Player %d Score: %d\n", i + 1, players[i].score);
    }

    // Determine winner
    if (players[0].score > players[1].score) {
        printf("Player 1 wins! Hooray!\n");
    } else if (players[0].score < players[1].score) {
        printf("Player 2 wins! Awesome!\n");
    } else {
        printf("It's a tie! What a game!\n");
    }
}

int main() {
    Player players[PLAYER_COUNT];
    printf("Welcome to the Cheerful Poker Game! Let's get started!\n");

    initializeDeck();
    shuffleDeck();

    for (int round = 0; round < 3; round++) {
        printf("\nStarting round %d...\n", round + 1);
        playRound(players);
    }

    printf("Thanks for playing! See you next time! Bye!\n");
    return 0;
}