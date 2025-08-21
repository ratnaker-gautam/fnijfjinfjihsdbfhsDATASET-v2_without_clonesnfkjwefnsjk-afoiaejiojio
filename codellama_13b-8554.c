//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: complex
/*
 * Bingo Simulator
 *
 * Simulates a game of Bingo, using a complex style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_NUMBERS 50
#define MAX_PLAYERS 10
#define MAX_CARDS 5

typedef struct {
    int number;
    int marked;
} card_t;

typedef struct {
    int player_id;
    card_t cards[MAX_CARDS];
} player_t;

void generate_numbers(int numbers[MAX_NUMBERS]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100 + 1;
    }
}

void print_card(card_t card) {
    printf("%d ", card.number);
}

void print_cards(player_t player) {
    for (int i = 0; i < MAX_CARDS; i++) {
        print_card(player.cards[i]);
    }
}

void mark_card(card_t card, int number) {
    if (card.number == number) {
        card.marked = 1;
    }
}

void mark_cards(player_t player, int number) {
    for (int i = 0; i < MAX_CARDS; i++) {
        mark_card(player.cards[i], number);
    }
}

void print_winner(player_t winner) {
    printf("Player %d wins!\n", winner.player_id);
}

void play_game(player_t players[MAX_PLAYERS], int numbers[MAX_NUMBERS]) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        mark_cards(players[i], numbers[i]);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].cards[0].marked == 1) {
            print_winner(players[i]);
            return;
        }
    }
}

int main() {
    player_t players[MAX_PLAYERS];
    int numbers[MAX_NUMBERS];

    generate_numbers(numbers);

    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        for (int j = 0; j < MAX_CARDS; j++) {
            players[i].cards[j].number = numbers[j];
            players[i].cards[j].marked = 0;
        }
    }

    play_game(players, numbers);

    return 0;
}