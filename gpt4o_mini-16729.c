//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char *suit;
    char *rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int score;
} Player;

void createDeck(Card *deck) {
    int index = 0;
    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 13; r++) {
            deck[index].suit = (char *)suits[s];
            deck[index].rank = (char *)ranks[r];
            index++;
        }
    }
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHands(Card *deck, Player *player1, Player *player2) {
    for (int i = 0; i < HAND_SIZE; i++) {
        player1->hand[i] = deck[i];
        player2->hand[i] = deck[i + HAND_SIZE];
    }
}

int calculateScore(Player *player) {
    // Simplified scoring; in a real poker game, more logic would be here
    for (int i = 0; i < HAND_SIZE; i++) {
        player->score += (player->hand[i].rank[0] - '0' < 0) ? 10 : player->hand[i].rank[0] - '0';
    }
    return player->score;
}

void displayHand(Player *player) {
    printf("Your cards of passion are:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("  %s of %s\n", player->hand[i].rank, player->hand[i].suit);
    }
}

int main() {
    srand(time(0));

    Card deck[DECK_SIZE];
    createDeck(deck);
    shuffleDeck(deck);

    Player player1 = { .score = 0 };
    Player player2 = { .score = 0 };

    dealHands(deck, &player1, &player2);

    printf("Welcome to the Poker of Hearts...\n\n");
    
    printf("Your partner awaits by the table...\n");
    displayHand(&player1);

    player1.score = calculateScore(&player1);
    player2.score = calculateScore(&player2);

    printf("\nYour score of love is: %d\n", player1.score);
    printf("Your partner's score of love is: %d\n", player2.score);

    if (player1.score > player2.score) {
        printf("You have won this round of hearts! Love shines brighter in your hand!\n");
    } else if (player1.score < player2.score) {
        printf("Alas! Your partner has won this round! But love conquers all, dear lover!\n");
    } else {
        printf("A tie! Love ties your hearts in this round of fate!\n");
    }

    return 0;
}