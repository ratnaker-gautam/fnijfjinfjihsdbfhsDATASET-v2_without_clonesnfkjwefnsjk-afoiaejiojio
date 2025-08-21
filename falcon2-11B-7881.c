//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 7

typedef struct Card {
    char suit[2];
    char rank[2];
} Card;

typedef struct Player {
    Card hand[HAND_SIZE];
    int score;
} Player;

typedef struct Deck {
    Card cards[NUM_CARDS];
    int top;
} Deck;

void shuffle(Deck* deck) {
    int i;
    for (i = NUM_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

void deal(Deck* deck, Player* player) {
    int i;
    for (i = 0; i < HAND_SIZE; i++) {
        int card = deck->top;
        deck->top--;
        player->hand[i].suit[0] = card / 13 + 'A';
        player->hand[i].rank[0] = (card % 13) + '0';
        printf("%c%c ", player->hand[i].suit[0], player->hand[i].rank[0]);
    }
    printf("\n");
}

int evaluate_hand(Player* player) {
    int i, score = 0;
    for (i = 0; i < HAND_SIZE; i++) {
        switch (player->hand[i].rank[0]) {
        case 'A': score += 4; break;
        case 'K': score += 3; break;
        case 'Q': score += 2; break;
        case 'J': score += 1; break;
        default: break;
        }
    }
    if (score >= 31) return 1;
    return 0;
}

void print_scores(Player players[2]) {
    int i;
    for (i = 0; i < 2; i++) {
        printf("Player %d: %d\n", i + 1, players[i].score);
    }
}

int main() {
    srand(time(NULL));
    Deck deck;
    Player player1, player2;
    printf("Dealing...\n");
    shuffle(&deck);
    deal(&deck, &player1);
    deal(&deck, &player2);
    int winner = evaluate_hand(&player1) > evaluate_hand(&player2)? 1 : 2;
    printf("%s wins!\n", winner == 1? "Player 1" : "Player 2");
    return 0;
}