//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char suit;
    int rank;
} Card;

typedef struct {
    Card hand[5];
    int score;
} Hand;

char *suits = "CHSD";
char *ranks = "23456789TJQKA";

int compare_hands(Hand *hand1, Hand *hand2) {
    if (hand1->score > hand2->score) {
        return 1;
    } else if (hand1->score < hand2->score) {
        return -1;
    } else {
        for (int i = 0; i < 5; i++) {
            if (hand1->hand[i].rank > hand2->hand[i].rank) {
                return 1;
            } else if (hand1->hand[i].rank < hand2->hand[i].rank) {
                return -1;
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    Hand player1;
    Hand player2;

    for (int i = 0; i < 5; i++) {
        player1.hand[i].suit = suits[rand() % 4];
        player1.hand[i].rank = ranks[rand() % 13];
        player2.hand[i].suit = suits[rand() % 4];
        player2.hand[i].rank = ranks[rand() % 13];
    }

    player1.score = 0;
    player2.score = 0;

    for (int i = 0; i < 5; i++) {
        if (player1.hand[i].rank == 'A') {
            player1.score += 11;
        } else if (player1.hand[i].rank == 'K') {
            player1.score += 10;
        } else if (player1.hand[i].rank == 'Q') {
            player1.score += 10;
        } else if (player1.hand[i].rank == 'J') {
            player1.score += 10;
        } else {
            player1.score += player1.hand[i].rank - '0';
        }
        if (player2.hand[i].rank == 'A') {
            player2.score += 11;
        } else if (player2.hand[i].rank == 'K') {
            player2.score += 10;
        } else if (player2.hand[i].rank == 'Q') {
            player2.score += 10;
        } else if (player2.hand[i].rank == 'J') {
            player2.score += 10;
        } else {
            player2.score += player2.hand[i].rank - '0';
        }
    }

    int result = compare_hands(&player1, &player2);

    if (result == 1) {
        printf("Player 1 wins!\n");
    } else if (result == -1) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}