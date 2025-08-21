//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 4
#define NUM_CARDS_PER_PLAYER 13

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card cards[NUM_CARDS_PER_PLAYER];
    int num_cards;
} Hand;

typedef struct {
    Hand hands[NUM_PLAYERS];
    Card deck[DECK_SIZE];
    int num_players;
    int current_player;
    bool game_over;
} Game;

void init_deck(Card deck[DECK_SIZE]) {
    int i = 0;
    for (int rank = 0; rank < 13; rank++) {
        for (int suit = 0; suit < 4; suit++) {
            deck[i].rank = rank;
            deck[i].suit = suit;
            i++;
        }
    }
}

void shuffle_deck(Card deck[DECK_SIZE]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_cards(Game *game) {
    int i = 0;
    for (int player = 0; player < game->num_players; player++) {
        for (int card = 0; card < NUM_CARDS_PER_PLAYER; card++) {
            game->hands[player].cards[card] = game->deck[i];
            i++;
        }
        game->hands[player].num_cards = NUM_CARDS_PER_PLAYER;
    }
}

void print_hand(Hand hand) {
    for (int i = 0; i < hand.num_cards; i++) {
        printf("%s of ", hand.cards[i].rank == 0 ? "Ace" : hand.cards[i].rank == 10 ? "Jack" : hand.cards[i].rank == 11 ? "Queen" : hand.cards[i].rank == 12 ? "King" : "other");
        printf("%s\n", hand.cards[i].suit == 0 ? "Spades" : hand.cards[i].suit == 1 ? "Hearts" : hand.cards[i].suit == 2 ? "Diamonds" : "Clubs");
    }
}

bool is_valid_move(Game *game, int player, int card) {
    if (card < 0 || card >= game->hands[player].num_cards) {
        return false;
    }
    return true;
}

void make_move(Game *game, int player, int card) {
    assert(is_valid_move(game, player, card));

    // Remove the card from the player's hand.
    for (int i = card; i < game->hands[player].num_cards - 1; i++) {
        game->hands[player].cards[i] = game->hands[player].cards[i + 1];
    }
    game->hands[player].num_cards--;

    // Check if the game is over.
    if (game->hands[player].num_cards == 0) {
        game->game_over = true;
    }
}

int main() {
    // Initialize the game.
    Game game;
    game.num_players = NUM_PLAYERS;
    game.current_player = 0;
    game.game_over = false;

    // Initialize the deck.
    init_deck(game.deck);

    // Shuffle the deck.
    shuffle_deck(game.deck);

    // Deal the cards.
    deal_cards(&game);

    // Play the game.
    while (!game.game_over) {
        // Get the player's move.
        int card;
        printf("Player %d, enter the card you want to play: ", game.current_player);
        scanf("%d", &card);

        // Validate the move.
        if (!is_valid_move(&game, game.current_player, card)) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Make the move.
        make_move(&game, game.current_player, card);

        // Print the player's hand.
        print_hand(game.hands[game.current_player]);

        // Advance to the next player.
        game.current_player = (game.current_player + 1) % game.num_players;
    }

    // Print the winner.
    printf("Player %d wins!\n", game.current_player);

    return 0;
}