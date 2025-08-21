//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 5
#define NUM_CARDS 52

typedef struct {
    char name[20];
    int cards[NUM_CARDS];
    int score;
} Player;

typedef struct {
    Player players[NUM_PLAYERS];
    int current_player;
} Game;

void shuffle_deck(int cards[], int n) {
    srand(time(0));
    for (int i = 0; i < n - 1; i++) {
        int j = rand() % (n - i);
        int temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void deal_cards(Game *game) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS; j++) {
            game->players[i].cards[j] = (rand() % 13) + 1;
        }
    }
    shuffle_deck(game->players[0].cards, NUM_CARDS);
}

void print_deck(Game *game) {
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("%d of %s\n", game->players[0].cards[i], game->players[0].cards[i] == 1? "Clubs" : "Spades");
    }
}

void play_round(Game *game) {
    int total_score = 0;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("%s's turn...\n", game->players[i].name);
        for (int j = 0; j < NUM_CARDS; j++) {
            if (game->players[i].cards[j] == 1) {
                total_score += 1;
                printf("Gained 1 point!\n");
            } else if (game->players[i].cards[j] == 11) {
                total_score += 11;
                printf("Gained 11 points!\n");
            } else {
                printf("Gained %d points!\n", game->players[i].cards[j]);
            }
        }
        game->players[i].score += total_score;
    }
    game->current_player = (game->current_player + 1) % NUM_PLAYERS;
}

void print_scores(Game *game) {
    printf("Scores:\n");
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("%s: %d\n", game->players[i].name, game->players[i].score);
    }
}

int main() {
    Game game;
    deal_cards(&game);
    print_deck(&game);
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("%s's turn...\n", game.players[i].name);
        play_round(&game);
        print_scores(&game);
    }
    return 0;
}