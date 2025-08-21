//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define NUM_PLAYERS 4
#define NUM_CARDS_PER_PLAYER 5
#define NUM_CARDS_IN_DECK 52

typedef enum {
    CLUBS,
    DIAMONDS,
    HEARTS,
    SPADES
} suit_t;

typedef enum {
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,
    ACE
} rank_t;

typedef struct {
    suit_t suit;
    rank_t rank;
} card_t;

typedef struct {
    card_t cards[NUM_CARDS_PER_PLAYER];
} hand_t;

typedef struct {
    hand_t hands[NUM_PLAYERS];
    card_t deck[NUM_CARDS_IN_DECK];
} game_t;

void create_deck(game_t *game) {
    int i = 0;
    for (suit_t suit = CLUBS; suit <= SPADES; suit++) {
        for (rank_t rank = TWO; rank <= ACE; rank++) {
            game->deck[i].suit = suit;
            game->deck[i].rank = rank;
            i++;
        }
    }
}

void shuffle_deck(game_t *game) {
    for (int i = 0; i < NUM_CARDS_IN_DECK; i++) {
        int random_index = rand() % NUM_CARDS_IN_DECK;
        card_t temp = game->deck[i];
        game->deck[i] = game->deck[random_index];
        game->deck[random_index] = temp;
    }
}

void deal_cards(game_t *game) {
    int card_index = 0;
    for (int player_index = 0; player_index < NUM_PLAYERS; player_index++) {
        for (int i = 0; i < NUM_CARDS_PER_PLAYER; i++) {
            game->hands[player_index].cards[i] = game->deck[card_index];
            card_index++;
        }
    }
}

int compare_cards(card_t card1, card_t card2) {
    if (card1.rank > card2.rank) {
        return 1;
    } else if (card1.rank < card2.rank) {
        return -1;
    } else {
        return 0;
    }
}

int compare_hands(hand_t hand1, hand_t hand2) {
    for (int i = 0; i < NUM_CARDS_PER_PLAYER; i++) {
        int comparison = compare_cards(hand1.cards[i], hand2.cards[i]);
        if (comparison != 0) {
            return comparison;
        }
    }

    return 0;
}

void print_card(card_t card) {
    char suit_char;
    switch (card.suit) {
        case CLUBS:
            suit_char = 'C';
            break;
        case DIAMONDS:
            suit_char = 'D';
            break;
        case HEARTS:
            suit_char = 'H';
            break;
        case SPADES:
            suit_char = 'S';
            break;
    }

    char rank_char;
    switch (card.rank) {
        case TWO:
            rank_char = '2';
            break;
        case THREE:
            rank_char = '3';
            break;
        case FOUR:
            rank_char = '4';
            break;
        case FIVE:
            rank_char = '5';
            break;
        case SIX:
            rank_char = '6';
            break;
        case SEVEN:
            rank_char = '7';
            break;
        case EIGHT:
            rank_char = '8';
            break;
        case NINE:
            rank_char = '9';
            break;
        case TEN:
            rank_char = 'T';
            break;
        case JACK:
            rank_char = 'J';
            break;
        case QUEEN:
            rank_char = 'Q';
            break;
        case KING:
            rank_char = 'K';
            break;
        case ACE:
            rank_char = 'A';
            break;
    }

    printf("%c%c ", rank_char, suit_char);
}

void print_hand(hand_t hand) {
    for (int i = 0; i < NUM_CARDS_PER_PLAYER; i++) {
        print_card(hand.cards[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    game_t game;
    create_deck(&game);
    shuffle_deck(&game);
    deal_cards(&game);

    for (int player_index = 0; player_index < NUM_PLAYERS; player_index++) {
        printf("Player %d: ", player_index + 1);
        print_hand(game.hands[player_index]);
    }

    int winning_player_index = 0;
    for (int player_index = 1; player_index < NUM_PLAYERS; player_index++) {
        int comparison = compare_hands(game.hands[winning_player_index], game.hands[player_index]);
        if (comparison < 0) {
            winning_player_index = player_index;
        }
    }

    printf("Player %d wins!\n", winning_player_index + 1);

    return 0;
}