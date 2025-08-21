//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 52

typedef struct {
    int number;
    int position;
} Card;

typedef struct {
    Card cards[MAX_CARDS];
    int turn;
    int matches;
    int total;
} Game;

void initGame(Game* game) {
    game->turn = 0;
    game->matches = 0;
    game->total = 0;
    for (int i = 0; i < MAX_CARDS; i++) {
        game->cards[i].number = i + 1;
        game->cards[i].position = i;
    }
}

int isMatch(Game* game, int card1, int card2) {
    return game->cards[card1].number == game->cards[card2].number;
}

void printGame(Game* game) {
    printf("Game state:\n");
    for (int i = 0; i < MAX_CARDS; i++) {
        printf("Card %d: %d\n", i + 1, game->cards[i].number);
    }
}

void flipCard(Game* game, int card) {
    game->cards[card].position = -1;
}

void shuffleCards(Game* game) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        Card temp = game->cards[i];
        game->cards[i] = game->cards[j];
        game->cards[j] = temp;
    }
}

void playGame(Game* game) {
    printf("New game.\n");
    initGame(game);
    shuffleCards(game);

    int correctMatches = 0;

    while (game->matches < game->total) {
        printf("Turn %d:\n", game->turn);
        for (int i = 0; i < MAX_CARDS; i++) {
            if (game->cards[i].position!= -1) {
                printf("Card %d: %d\n", i + 1, game->cards[i].number);
            }
        }

        int card1, card2;
        printf("Pick two cards:\n");
        scanf("%d %d", &card1, &card2);

        if (isMatch(game, card1, card2)) {
            flipCard(game, card1);
            flipCard(game, card2);
            correctMatches++;
        }

        game->turn++;
    }

    printf("Game over.\n");
    printf("Matches: %d\n", correctMatches);
}

int main() {
    srand(time(NULL));

    Game game;
    initGame(&game);
    playGame(&game);

    return 0;
}