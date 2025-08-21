//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10

typedef struct {
    int id;
    char name[20];
} Player;

typedef struct {
    int id;
    char name[20];
    int score;
} Card;

void generateCard(Card *card) {
    card->id = rand() % MAX_CARDS;
    card->name[0] = 'B';
    card->name[1] = 'I';
    card->name[2] = 'N';
    card->name[3] = 'G';
    card->name[4] = 'O';
    card->score = rand() % 100;
}

void printCard(Card card) {
    printf("%d. %s (%d points)\n", card.id, card.name, card.score);
}

void generatePlayer(Player *player) {
    player->id = rand() % MAX_PLAYERS;
    sprintf(player->name, "Player %d", player->id + 1);
}

void printPlayer(Player player) {
    printf("%s\n", player.name);
}

void playGame(Player *players, Card *cards) {
    int i, j, k;
    int maxScore = 0;
    int maxScorePlayer = 0;

    srand(time(NULL));

    for (i = 0; i < MAX_PLAYERS; i++) {
        generatePlayer(&players[i]);
    }

    for (i = 0; i < MAX_CARDS; i++) {
        generateCard(&cards[i]);
    }

    for (i = 0; i < MAX_PLAYERS; i++) {
        for (j = 0; j < MAX_CARDS; j++) {
            if (cards[j].score > maxScore) {
                maxScore = cards[j].score;
                maxScorePlayer = i;
            }
        }
    }

    printf("The winner is Player %d with a score of %d!\n", maxScorePlayer + 1, maxScore);
}

int main() {
    Player players[MAX_PLAYERS];
    Card cards[MAX_CARDS];

    playGame(players, cards);

    return 0;
}