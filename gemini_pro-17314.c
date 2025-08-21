//GEMINI-pro DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 13

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    Card hand[MAX_CARDS];
    int num_cards;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int current_player;
    int winning_player;
} Game;

void init_deck(Card deck[]) {
    int i, j;
    char suits[] = {'C', 'D', 'H', 'S'};

    for (i = 0; i < MAX_CARDS; i++) {
        deck[i].value = i + 1;
        deck[i].suit = suits[i / 4];
    }
}

void shuffle_deck(Card deck[]) {
    int i, j;
    Card tmp;

    for (i = 0; i < MAX_CARDS; i++) {
        j = rand() % MAX_CARDS;
        tmp = deck[i];
        deck[i] = deck[j];
        deck[j] = tmp;
    }
}

void deal_cards(Game *game, Card deck[]) {
    int i, j, k;

    for (i = 0; i < MAX_PLAYERS; i++) {
        for (j = 0; j < MAX_CARDS; j++) {
            game->players[i].hand[j] = deck[k++];
        }
        game->players[i].num_cards = MAX_CARDS;
    }
}

void print_hand(Player *player) {
    int i;

    printf("Hand: ");
    for (i = 0; i < player->num_cards; i++) {
        printf("%d%c ", player->hand[i].value, player->hand[i].suit);
    }
    printf("\n");
}

int compare_cards(Card *card1, Card *card2) {
    if (card1->value > card2->value) {
        return 1;
    } else if (card1->value < card2->value) {
        return -1;
    } else {
        return 0;
    }
}

int play_card(Game *game, int player, Card card) {
    int i;

    for (i = 0; i < game->players[player].num_cards; i++) {
        if (game->players[player].hand[i].value == card.value &&
            game->players[player].hand[i].suit == card.suit) {
            break;
        }
    }

    if (i == game->players[player].num_cards) {
        return 0;
    }

    game->players[player].hand[i] = game->players[player].hand[game->players[player].num_cards - 1];
    game->players[player].num_cards--;

    return 1;
}

int check_winner(Game *game) {
    int i;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (game->players[i].num_cards == 0) {
            return i;
        }
    }

    return -1;
}

void play_game(Game *game) {
    Card current_card;
    int i, winner;

    while ((winner = check_winner(game)) == -1) {
        current_card = game->players[game->current_player].hand[0];
        printf("Player %d's turn\n", game->current_player + 1);
        print_hand(&game->players[game->current_player]);

        if (play_card(game, game->current_player, current_card)) {
            printf("Player %d played %d%c\n", game->current_player + 1,
                   current_card.value, current_card.suit);
        } else {
            printf("Player %d drew a card\n", game->current_player + 1);
            game->players[game->current_player].hand[game->players[game->current_player].num_cards++] = game->players[game->current_player].hand[0];
        }

        game->current_player = (game->current_player + 1) % MAX_PLAYERS;
    }

    printf("Player %d wins!\n", winner + 1);
}

int main() {
    Game game;
    Card deck[MAX_CARDS];

    srand(time(NULL));

    init_deck(deck);
    shuffle_deck(deck);
    deal_cards(&game, deck);

    play_game(&game);

    return 0;
}