//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 32
#define NUM_ROWS 4
#define NUM_COLS 8
#define MATCH 1
#define NO_MATCH 0
#define FLIP_CARD 3
#define FLIP_BACK 4

int cards[NUM_CARDS];
int num_cards = 0;
int match_count = 0;

void init_cards() {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        cards[i] = i + 1;
    }
    srand(time(NULL));
    for (i = 0; i < NUM_CARDS / 2; i++) {
        int j = rand() % NUM_CARDS;
        int tmp = cards[i];
        cards[i] = cards[j];
        cards[j] = tmp;
    }
    num_cards = NUM_CARDS;
}

void print_card(int card) {
    if (card == FLIP_CARD || card == FLIP_BACK) {
        printf("-");
    } else {
        printf("%d", card);
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            print_card(cards[i * NUM_COLS + j]);
        }
        printf("\n");
    }
}

int check_match(int card1, int card2) {
    return card1 == card2;
}

int check_win() {
    return match_count == NUM_CARDS / 2;
}

void flip_card(int row, int col) {
    if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS) {
        int card = cards[row * NUM_COLS + col];
        if (card == FLIP_CARD || card == FLIP_BACK) {
            cards[row * NUM_COLS + col] = FLIP_BACK;
        } else if (card == FLIP_BACK) {
            cards[row * NUM_COLS + col] = FLIP_CARD;
        } else {
            cards[row * NUM_COLS + col] = FLIP_CARD;
            match_count++;
        }
    }
}

void game_loop() {
    int choice;
    while (!check_win()) {
        print_board();
        printf("Choose a card: ");
        scanf("%d", &choice);
        int row = choice / NUM_COLS;
        int col = choice % NUM_COLS;
        flip_card(row, col);
    }
    printf("You win!\n");
}

int main() {
    init_cards();
    game_loop();
    return 0;
}