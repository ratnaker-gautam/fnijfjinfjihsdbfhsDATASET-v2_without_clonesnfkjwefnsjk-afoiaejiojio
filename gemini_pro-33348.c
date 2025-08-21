//GEMINI-pro DATASET v1.0 Category: Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define NUM_RANKS 13
#define NUM_SUITS 4

typedef enum {
    SPADES,
    HEARTS,
    DIAMONDS,
    CLUBS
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
    rank_t rank;
    suit_t suit;
} card_t;

typedef struct {
    char name[32];
    int score;
    card_t hand[MAX_CARDS];
    int num_cards;
} player_t;

card_t deck[MAX_CARDS];
player_t players[MAX_PLAYERS];
int num_players;

void create_deck() {
    int i, j;
    for (i = 0; i < NUM_SUITS; i++) {
        for (j = 0; j < NUM_RANKS; j++) {
            deck[i * NUM_RANKS + j].suit = i;
            deck[i * NUM_RANKS + j].rank = j;
        }
    }
}

void shuffle_deck() {
    int i, j, k;
    card_t temp;
    for (i = 0; i < MAX_CARDS; i++) {
        j = rand() % MAX_CARDS;
        k = rand() % MAX_CARDS;
        temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
        temp = deck[i];
        deck[i] = deck[k];
        deck[k] = temp;
    }
}

void deal_cards() {
    int i, j;
    for (i = 0; i < num_players; i++) {
        for (j = 0; j < 5; j++) {
            players[i].hand[j] = deck[i * 5 + j];
            players[i].num_cards++;
        }
    }
}

void print_card(card_t card) {
    char rank_str[3];
    char suit_str[3];
    switch (card.rank) {
        case TWO:
            strcpy(rank_str, "2");
            break;
        case THREE:
            strcpy(rank_str, "3");
            break;
        case FOUR:
            strcpy(rank_str, "4");
            break;
        case FIVE:
            strcpy(rank_str, "5");
            break;
        case SIX:
            strcpy(rank_str, "6");
            break;
        case SEVEN:
            strcpy(rank_str, "7");
            break;
        case EIGHT:
            strcpy(rank_str, "8");
            break;
        case NINE:
            strcpy(rank_str, "9");
            break;
        case TEN:
            strcpy(rank_str, "10");
            break;
        case JACK:
            strcpy(rank_str, "J");
            break;
        case QUEEN:
            strcpy(rank_str, "Q");
            break;
        case KING:
            strcpy(rank_str, "K");
            break;
        case ACE:
            strcpy(rank_str, "A");
            break;
    }
    switch (card.suit) {
        case SPADES:
            strcpy(suit_str, "S");
            break;
        case HEARTS:
            strcpy(suit_str, "H");
            break;
        case DIAMONDS:
            strcpy(suit_str, "D");
            break;
        case CLUBS:
            strcpy(suit_str, "C");
            break;
    }
    printf("%s%s", rank_str, suit_str);
}

void print_hand(player_t player) {
    int i;
    for (i = 0; i < player.num_cards; i++) {
        print_card(player.hand[i]);
        printf(" ");
    }
    printf("\n");
}

void print_players() {
    int i;
    for (i = 0; i < num_players; i++) {
        printf("%s (%d): ", players[i].name, players[i].score);
        print_hand(players[i]);
    }
}

int main() {
    int i;
    srand(time(NULL));
    create_deck();
    shuffle_deck();
    num_players = 4;
    strcpy(players[0].name, "Player 1");
    strcpy(players[1].name, "Player 2");
    strcpy(players[2].name, "Player 3");
    strcpy(players[3].name, "Player 4");
    deal_cards();
    print_players();
    return 0;
}