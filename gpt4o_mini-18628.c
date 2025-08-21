//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 2
#define COMMUNITY_SIZE 5

typedef struct {
    char *suit;
    char *rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
char *ranks[] = {
    "2", "3", "4", "5", "6", "7", "8", "9", "10",
    "J", "Q", "K", "A"
};

Card deck[DECK_SIZE];
int deckIndex = 0;

void initializeDeck() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[deckIndex].suit = suits[i];
            deck[deckIndex].rank = ranks[j];
            deckIndex++;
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
    deckIndex = 0; // Reset the deck index after shuffling
}

void dealCard(Player *player) {
    player->hand[player->score] = deck[deckIndex++];
    player->score++;
}

void printHand(Player player) {
    printf("Player Hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        if (i < player.score) {
            printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
        }
    }
}

void printCommunityCards(Card communityCards[COMMUNITY_SIZE]) {
    printf("Community Cards:\n");
    for (int i = 0; i < COMMUNITY_SIZE; i++) {
        printf("%s of %s\n", communityCards[i].rank, communityCards[i].suit);
    }
}

void dealCommunityCards(Card communityCards[COMMUNITY_SIZE]) {
    for (int i = 0; i < COMMUNITY_SIZE; i++) {
        communityCards[i] = deck[deckIndex++];
    }
}

int main() {
    Player player1 = {{}, 0};
    Player player2 = {{}, 0};
    Card communityCards[COMMUNITY_SIZE];

    initializeDeck();
    shuffleDeck();

    dealCard(&player1);
    dealCard(&player1);
    dealCard(&player2);
    dealCard(&player2);

    dealCommunityCards(communityCards);

    printf("=== Poker Game ===\n\n");

    printHand(player1);
    printHand(player2);
    printCommunityCards(communityCards);

    // Simple scoring based on ranks (placeholder logic)
    player1.score = (player1.hand[0].rank[0] - '0') + (player1.hand[1].rank[0] - '0');
    player2.score = (player2.hand[0].rank[0] - '0') + (player2.hand[1].rank[0] - '0');

    printf("\nPlayer 1 Score: %d\n", player1.score);
    printf("Player 2 Score: %d\n", player2.score);

    if (player1.score > player2.score) {
        printf("Player 1 wins!\n");
    } else if (player2.score > player1.score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}