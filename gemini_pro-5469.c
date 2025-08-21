//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define CARDS 52
#define PLAYERS 4

typedef struct {
    int number;
    bool matched;
} card;

typedef struct {
    card cards[CARDS];
    bool out;
} player;

void shuffle(card *cards) {
    int i, j;
    for (i = 0; i < CARDS; i++) {
        j = rand() % CARDS;
        card temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

void deal(card *cards, player *players) {
    for (int i = 0; i < CARDS; i++) {
        int player_index = i % PLAYERS;
        players[player_index].cards[i / PLAYERS] = cards[i];
    }
}

void print_board(player *players) {
    for (int i = 0; i < PLAYERS; i++) {
        printf("Player %d: ", i + 1);
        for (int j = 0; j < CARDS; j++) {
            if (players[i].cards[j].matched) {
                printf("[ ] ");
            } else {
                printf("[%2d] ", players[i].cards[j].number);
            }
        }
        printf("\n");
    }
}

void print_match(card card1, card card2) {
    printf("Matched: %d, %d\n", card1.number, card2.number);
}

int main() {
    srand(time(NULL));
    card cards[CARDS];
    for (int i = 0; i < CARDS; i++) {
        cards[i].number = i + 1;
        cards[i].matched = false;
    }
    player players[PLAYERS];
    for (int i = 0; i < PLAYERS; i++) {
        players[i].out = false;
    }
    shuffle(cards);
    deal(cards, players);
    while (true) {
        print_board(players);
        int player_index, card1_index, card2_index;
        printf("Player %d, enter two card indices (0-%d): ", rand() % PLAYERS + 1, CARDS - 1);
        scanf("%d %d", &card1_index, &card2_index);
        card card1 = players[player_index].cards[card1_index];
        card card2 = players[player_index].cards[card2_index];
        if (card1.matched || card2.matched) {
            printf("Invalid selection. Try again.\n");
            continue;
        }
        if (card1.number == card2.number) {
            card1.matched = true;
            card2.matched = true;
            print_match(card1, card2);
            bool all_matched = true;
            for (int i = 0; i < PLAYERS; i++) {
                for (int j = 0; j < CARDS; j++) {
                    if (!players[i].cards[j].matched) {
                        all_matched = false;
                        break;
                    }
                }
                if (!all_matched) {
                    break;
                }
            }
            if (all_matched) {
                printf("Congratulations! All cards matched.\n");
                break;
            }
        } else {
            printf("No match. Try again.\n");
        }
    }
    return 0;
}