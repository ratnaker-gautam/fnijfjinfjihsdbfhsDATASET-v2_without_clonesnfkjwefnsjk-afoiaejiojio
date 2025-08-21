//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 13

enum {
    CARD_TYPE_NORMAL,
    CARD_TYPE_WILD,
    CARD_TYPE_WILD_DRAW_4,
} card_type;

enum {
    CARD_COLOR_RED,
    CARD_COLOR_YELLOW,
    CARD_COLOR_GREEN,
    CARD_COLOR_BLUE,
} card_color;

typedef struct {
    int32_t type;
    int32_t color;
    int32_t number;
} card_t;

typedef struct {
    card_t *cards[MAX_ROUNDS];
    int32_t num_cards;
} player_t;

typedef struct {
    player_t players[MAX_PLAYERS];
    int32_t current_player;
    card_t top_card;
} game_t;

game_t game;

void init_game() {
    for (int32_t i = 0; i < MAX_PLAYERS; i++) {
        game.players[i].num_cards = 0;
    }
    game.current_player = 0;
    game.top_card.type = CARD_TYPE_NORMAL;
    game.top_card.color = CARD_COLOR_RED;
    game.top_card.number = 7;
}

void deal_cards() {
    for (int32_t i = 0; i < MAX_PLAYERS; i++) {
        for (int32_t j = 0; j < 7; j++) {
            card_t *card = malloc(sizeof(card_t));
            card->type = rand() % 3;
            card->color = rand() % 4;
            card->number = rand() % 13;
            game.players[i].cards[game.players[i].num_cards++] = card;
        }
    }
}

int32_t is_valid_move(card_t *card) {
    return (card->type == game.top_card.type ||
            card->color == game.top_card.color ||
            card->number == game.top_card.number);
}

void play_card(int32_t player, card_t *card) {
    if (!is_valid_move(card)) {
        return;
    }
    game.top_card = *card;
    for (int32_t i = 0; i < game.players[player].num_cards; i++) {
        if (game.players[player].cards[i] == card) {
            for (int32_t j = i; j < game.players[player].num_cards - 1; j++) {
                game.players[player].cards[j] = game.players[player].cards[j + 1];
            }
            game.players[player].num_cards--;
            break;
        }
    }
    game.current_player = (game.current_player + 1) % MAX_PLAYERS;
}

int32_t draw_card(int32_t player) {
    card_t *card = malloc(sizeof(card_t));
    card->type = rand() % 3;
    card->color = rand() % 4;
    card->number = rand() % 13;
    game.players[player].cards[game.players[player].num_cards++] = card;
    return is_valid_move(card);
}

int32_t check_winner() {
    for (int32_t i = 0; i < MAX_PLAYERS; i++) {
        if (game.players[i].num_cards == 0) {
            return i;
        }
    }
    return -1;
}

void print_game() {
    printf("Top card: %d %d %d\n", game.top_card.type, game.top_card.color, game.top_card.number);
    for (int32_t i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d: ", i);
        for (int32_t j = 0; j < game.players[i].num_cards; j++) {
            printf("%d %d %d ", game.players[i].cards[j]->type, game.players[i].cards[j]->color, game.players[i].cards[j]->number);
        }
        printf("\n");
    }
}

int32_t main() {
    init_game();
    deal_cards();

    while (1) {
        int32_t player = game.current_player;
        print_game();

        printf("Player %d's turn:\n", player);
        int32_t valid_move = 0;
        for (int32_t i = 0; i < game.players[player].num_cards; i++) {
            if (is_valid_move(game.players[player].cards[i])) {
                valid_move = 1;
                break;
            }
        }

        if (valid_move) {
            int32_t card_index;
            printf("Enter card index (0-%d): ", game.players[player].num_cards - 1);
            scanf("%d", &card_index);
            play_card(player, game.players[player].cards[card_index]);
        } else {
            if (draw_card(player)) {
                printf("Player %d drew a card.\n", player);
            } else {
                printf("Player %d has no valid moves.\n", player);
            }
        }

        int32_t winner = check_winner();
        if (winner != -1) {
            printf("Player %d wins!\n", winner);
            break;
        }

        game.current_player = (game.current_player + 1) % MAX_PLAYERS;
    }

    return 0;
}