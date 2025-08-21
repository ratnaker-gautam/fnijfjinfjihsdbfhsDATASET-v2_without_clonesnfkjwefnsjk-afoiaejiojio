//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_CARDS 100
#define MAX_PLAYERS 10
#define MAX_NUMBERS 75
#define MAX_CALLS 50

typedef struct {
    char name[20];
    int card[MAX_CARDS];
    int num_cards;
} Player;

void generate_card(int card[MAX_CARDS]) {
    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        card[i] = rand() % 15 + 1;
    }
}

void print_card(int card[MAX_CARDS]) {
    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        printf("%d ", card[i]);
    }
    printf("\n");
}

void shuffle_deck(int deck[MAX_NUMBERS]) {
    int i, j;
    for (i = 0; i < MAX_NUMBERS; i++) {
        j = rand() % MAX_NUMBERS;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void draw_number(int deck[MAX_NUMBERS], int num) {
    int i;
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (deck[i] == num) {
            deck[i] = 0;
            break;
        }
    }
}

void play_bingo(Player players[MAX_PLAYERS], int deck[MAX_NUMBERS]) {
    int i, j;
    char input[20];
    for (i = 0; i < MAX_CALLS; i++) {
        printf("Player %d's turn:\n", i + 1);
        scanf("%s", input);
        if (strcmp(input, "bingo") == 0) {
            printf("Player %d has won!\n", i + 1);
            return;
        }
        for (j = 0; j < players[i].num_cards; j++) {
            if (deck[players[i].card[j]] == 0) {
                players[i].card[j] = 0;
            }
        }
    }
    printf("Tie game.\n");
}

int main() {
    srand(time(NULL));
    int deck[MAX_NUMBERS];
    shuffle_deck(deck);
    Player players[MAX_PLAYERS];
    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        generate_card(players[i].card);
        players[i].num_cards = MAX_CARDS;
    }
    play_bingo(players, deck);
    return 0;
}