//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 5
#define MAX_CARDS 13
#define SUIT_VALUES "Clubs\0Diamonds\0Hearts\0Spades\0"
#define RANK_VALUES "Ace\02\03\04\05\06\07\08\09\010\0Jack\0Queen\0King\0"

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    int player_id;
    int hand[MAX_CARDS];
} Player;

typedef struct {
    int num_players;
    Player players[NUM_PLAYERS];
} Game;

void deal_cards(Game *game) {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < game->num_players; i++) {
        for (j = 0; j < MAX_CARDS; j++) {
            int suit = rand() % 4;
            int rank = rand() % 13;
            game->players[i].hand[j] = (rank * 13 + suit);
        }
    }
}

void print_player_hand(Game *game, int player_id) {
    int i;
    printf("Player %d's hand:\n", player_id);
    for (i = 0; i < game->num_players; i++) {
        printf("%s %s\n", RANK_VALUES[game->players[i].hand[i]], SUIT_VALUES[game->players[i].hand[i] / 13]);
    }
}

void print_game_status(Game *game) {
    int i;
    printf("Current game status:\n");
    for (i = 0; i < game->num_players; i++) {
        printf("Player %d: ", i);
        print_player_hand(game, i);
    }
    printf("\n");
}

void main(void) {
    Game game;
    srand(time(NULL));

    game.num_players = NUM_PLAYERS;
    game.players[0].player_id = 1;
    game.players[1].player_id = 2;
    game.players[2].player_id = 3;
    game.players[3].player_id = 4;
    game.players[4].player_id = 5;

    deal_cards(&game);
    print_game_status(&game);

    return 0;
}