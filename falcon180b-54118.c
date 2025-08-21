//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 100
#define MAX_BALLS 100

typedef struct {
    int id;
    char name[20];
    int score;
} Player;

typedef struct {
    int id;
    char name[20];
} Card;

void generateCard(Card* card) {
    int letter = rand() % 26 + 'A';
    int number = rand() % 15 + 1;

    sprintf(card->name, "%c%d", letter, number);
}

void generateCards(Card* cards, int numCards) {
    for (int i = 0; i < numCards; i++) {
        generateCard(&cards[i]);
    }
}

void printCard(Card* card) {
    printf("%s\n", card->name);
}

void generateBalls(int* balls, int numBalls) {
    for (int i = 0; i < numBalls; i++) {
        balls[i] = rand() % 75 + 1;
    }
}

void printBall(int ball) {
    printf("%d\n", ball);
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    Card cards[MAX_CARDS];
    int balls[MAX_BALLS];

    int numPlayers = rand() % MAX_PLAYERS + 1;
    int numCards = rand() % MAX_CARDS + 1;
    int numBalls = rand() % MAX_BALLS + 1;

    for (int i = 0; i < numPlayers; i++) {
        players[i].id = i + 1;
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].score = 0;
    }

    generateCards(cards, numCards);

    for (int i = 0; i < numBalls; i++) {
        generateBalls(&balls[i], numBalls);
    }

    for (int i = 0; i < numPlayers; i++) {
        printf("Player %d's cards:\n", players[i].id);
        for (int j = 0; j < numCards; j++) {
            printCard(&cards[j]);
        }
    }

    for (int i = 0; i < numBalls; i++) {
        printf("Ball #%d: %d\n", i + 1, balls[i]);
    }

    return 0;
}