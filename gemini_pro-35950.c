//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_HAND_SIZE 13

typedef struct {
    int rank;
    int suit;
} card_t;

typedef struct {
    card_t cards[MAX_HAND_SIZE];
    int num_cards;
} hand_t;

typedef struct {
    hand_t hands[MAX_PLAYERS];
    int num_players;
    int current_player;
    card_t deck[MAX_CARDS];
    int num_cards_in_deck;
} game_t;

void print_card(card_t card) {
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"C", "D", "H", "S"};
    printf("%s%s", ranks[card.rank], suits[card.suit]);
}

void print_hand(hand_t hand) {
    for (int i = 0; i < hand.num_cards; i++) {
        print_card(hand.cards[i]);
        printf(" ");
    }
    printf("\n");
}

void shuffle_deck(game_t *game) {
    srand(time(NULL));
    for (int i = 0; i < MAX_CARDS; i++) {
        int r = rand() % MAX_CARDS;
        card_t temp = game->deck[i];
        game->deck[i] = game->deck[r];
        game->deck[r] = temp;
    }
}

void deal_cards(game_t *game) {
    for (int i = 0; i < game->num_players; i++) {
        for (int j = 0; j < MAX_HAND_SIZE; j++) {
            game->hands[i].cards[j] = game->deck[game->num_cards_in_deck++];
            game->hands[i].num_cards++;
        }
    }
}

int compare_cards(card_t card1, card_t card2) {
    if (card1.rank == card2.rank) {
        return card1.suit - card2.suit;
    } else {
        return card1.rank - card2.rank;
    }
}

int find_winning_card(hand_t hand) {
    int winning_card_index = 0;
    for (int i = 1; i < hand.num_cards; i++) {
        if (compare_cards(hand.cards[i], hand.cards[winning_card_index]) > 0) {
            winning_card_index = i;
        }
    }
    return winning_card_index;
}

int play_round(game_t *game) {
    // Get the winning card from each player
    int winning_cards[MAX_PLAYERS];
    for (int i = 0; i < game->num_players; i++) {
        winning_cards[i] = find_winning_card(game->hands[i]);
    }

    // Find the player with the highest card
    int winning_player = 0;
    for (int i = 1; i < game->num_players; i++) {
        if (compare_cards(game->hands[i].cards[winning_cards[i]], game->hands[winning_player].cards[winning_cards[winning_player]]) > 0) {
            winning_player = i;
        }
    }

    // Give the winning player the cards from the other players
    for (int i = 0; i < game->num_players; i++) {
        if (i != winning_player) {
            for (int j = 0; j < MAX_HAND_SIZE; j++) {
                game->hands[winning_player].cards[game->hands[winning_player].num_cards++] = game->hands[i].cards[j];
            }
            game->hands[i].num_cards = 0;
        }
    }

    // Return the winning player
    return winning_player;
}

int main() {
    // Create a new game
    game_t game;

    // Initialize the game
    game.num_players = 4;
    game.current_player = 0;
    game.num_cards_in_deck = 0;

    // Create the deck
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            game.deck[game.num_cards_in_deck].rank = j;
            game.deck[game.num_cards_in_deck].suit = i;
            game.num_cards_in_deck++;
        }
    }

    // Shuffle the deck
    shuffle_deck(&game);

    // Deal the cards
    deal_cards(&game);

    // Play the game
    while (game.num_cards_in_deck > 0) {
        // Play a round
        int winning_player = play_round(&game);

        // Print the winning player's hand
        printf("Player %d won the round with: ", winning_player + 1);
        print_hand(game.hands[winning_player]);

        // Increment the current player
        game.current_player = (game.current_player + 1) % game.num_players;
    }

    // Print the winner of the game
    int winning_player = 0;
    for (int i = 1; i < game.num_players; i++) {
        if (game.hands[i].num_cards > game.hands[winning_player].num_cards) {
            winning_player = i;
        }
    }
    printf("Player %d won the game!\n", winning_player + 1);

    return 0;
}