//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10

typedef struct {
    int id;
    char name[20];
    int score;
} Player;

typedef struct {
    int id;
    char name[20];
    int score;
} Card;

void generateCard(Card* card) {
    card->id = rand() % MAX_CARDS;
    sprintf(card->name, "Card %d", card->id);
    card->score = rand() % 100;
}

void printCard(Card card) {
    printf("ID: %d\nName: %s\nScore: %d\n", card.id, card.name, card.score);
}

void generatePlayer(Player* player) {
    player->id = rand() % MAX_PLAYERS;
    sprintf(player->name, "Player %d", player->id);
    player->score = 0;
}

void printPlayer(Player player) {
    printf("ID: %d\nName: %s\nScore: %d\n", player.id, player.name, player.score);
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    Card cards[MAX_CARDS];

    int numPlayers = rand() % MAX_PLAYERS + 1;
    int numCards = rand() % MAX_CARDS + 1;

    for (int i = 0; i < numPlayers; i++) {
        generatePlayer(&players[i]);
        printf("Player %d joined the game!\n", players[i].id);
    }

    for (int i = 0; i < numCards; i++) {
        generateCard(&cards[i]);
        printf("Card %d was added to the deck!\n", cards[i].id);
    }

    int turn = 0;
    while (1) {
        if (turn >= numPlayers) {
            break;
        }

        int playerId = rand() % numPlayers;
        Player* player = &players[playerId];

        Card card = cards[rand() % numCards];
        printCard(card);

        player->score += card.score;
        printf("Player %d gained %d points!\n", playerId, card.score);

        turn++;
    }

    for (int i = 0; i < numPlayers; i++) {
        printPlayer(players[i]);
    }

    return 0;
}