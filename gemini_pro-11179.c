//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_HAND_SIZE 10

typedef struct {
    char *name;
    int score;
    int hand[MAX_HAND_SIZE];
    int hand_size;
} player_t;

typedef struct {
    int deck[MAX_CARDS];
    int deck_size;
} deck_t;

void init_deck(deck_t *deck) {
    for (int i = 0; i < MAX_CARDS; i++) {
        deck->deck[i] = i;
    }
    deck->deck_size = MAX_CARDS;
}

void shuffle_deck(deck_t *deck) {
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        int temp = deck->deck[i];
        deck->deck[i] = deck->deck[j];
        deck->deck[j] = temp;
    }
}

void deal_cards(deck_t *deck, player_t *players, int num_players) {
    for (int i = 0; i < num_players; i++) {
        for (int j = 0; j < MAX_HAND_SIZE; j++) {
            players[i].hand[j] = deck->deck[deck->deck_size - 1];
            deck->deck_size--;
            players[i].hand_size++;
        }
    }
}

void print_hand(player_t *player) {
    printf("%s's hand: ", player->name);
    for (int i = 0; i < player->hand_size; i++) {
        printf("%d ", player->hand[i]);
    }
    printf("\n");
}

int get_card_value(int card) {
    return card % 13 + 1;
}

int get_card_suit(int card) {
    return card / 13;
}

int compare_cards(int card1, int card2) {
    int value1 = get_card_value(card1);
    int value2 = get_card_value(card2);
    if (value1 > value2) {
        return 1;
    } else if (value1 == value2) {
        return 0;
    } else {
        return -1;
    }
}

int get_player_score(player_t *player) {
    int score = 0;
    for (int i = 0; i < player->hand_size; i++) {
        int card = player->hand[i];
        int value = get_card_value(card);
        if (value >= 10) {
            score += 10;
        } else {
            score += value;
        }
    }
    return score;
}

int main() {
    // Initialize the deck
    deck_t deck;
    init_deck(&deck);

    // Shuffle the deck
    shuffle_deck(&deck);

    // Create the players
    player_t players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].name = malloc(20);
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].score = 0;
        players[i].hand_size = 0;
    }

    // Deal the cards
    deal_cards(&deck, players, MAX_PLAYERS);

    // Print the hands
    for (int i = 0; i < MAX_PLAYERS; i++) {
        print_hand(&players[i]);
    }

    // Get the player scores
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = get_player_score(&players[i]);
    }

    // Find the winner
    int max_score = -1;
    int winner = -1;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].score > max_score) {
            max_score = players[i].score;
            winner = i;
        }
    }

    // Print the winner
    printf("The winner is %s with a score of %d\n", players[winner].name, players[winner].score);

    // Free the memory
    for (int i = 0; i < MAX_PLAYERS; i++) {
        free(players[i].name);
    }

    return 0;
}