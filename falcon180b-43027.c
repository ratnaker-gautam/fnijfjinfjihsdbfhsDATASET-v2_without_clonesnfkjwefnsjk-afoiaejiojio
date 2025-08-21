//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 75
#define MAX_ROWS 5
#define MAX_COLUMNS 5

typedef struct {
    int id;
    char name[20];
} Player;

typedef struct {
    int row;
    int column;
} Cell;

typedef struct {
    int id;
    char name[20];
    int score;
} BingoCard;

typedef struct {
    int num_players;
    Player players[MAX_PLAYERS];
    int num_cards;
    BingoCard cards[MAX_CARDS];
} BingoGame;

void init_game(BingoGame* game) {
    game->num_players = 0;
    game->num_cards = 0;
}

void add_player(BingoGame* game, int id, char* name) {
    if (game->num_players >= MAX_PLAYERS) {
        printf("Error: Too many players.\n");
        return;
    }

    Player player = {id, name};
    game->players[game->num_players++] = player;
}

void add_card(BingoGame* game, int id, char* name) {
    if (game->num_cards >= MAX_CARDS) {
        printf("Error: Too many cards.\n");
        return;
    }

    BingoCard card = {id, name, 0};
    game->cards[game->num_cards++] = card;
}

void print_card(BingoCard card) {
    printf("Card %d - %s\n", card.id, card.name);
    printf("Score: %d\n", card.score);
}

void print_game(BingoGame game) {
    printf("Number of players: %d\n", game.num_players);
    for (int i = 0; i < game.num_players; i++) {
        printf("Player %d - %s\n", game.players[i].id, game.players[i].name);
    }

    printf("Number of cards: %d\n", game.num_cards);
    for (int i = 0; i < game.num_cards; i++) {
        print_card(game.cards[i]);
    }
}

int main() {
    srand(time(NULL));

    BingoGame game;
    init_game(&game);

    add_player(&game, 1, "Alice");
    add_player(&game, 2, "Bob");
    add_player(&game, 3, "Charlie");

    add_card(&game, 1, "Card 1");
    add_card(&game, 2, "Card 2");
    add_card(&game, 3, "Card 3");

    print_game(game);

    return 0;
}