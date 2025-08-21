//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BINGO_CARDS 5
#define MAX_NUM_BALLS 20

typedef struct BingoCard {
    int numbers[5][5];
    int is_winner;
} BingoCard;

void generate_bingo_card(BingoCard *card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card->numbers[i][j] = rand() % MAX_NUM_BALLS + 1;
        }
    }
    card->is_winner = 0;
}

void check_bingo(BingoCard *card) {
    // Check columns
    for (int i = 0; i < 5; i++) {
        if (card->numbers[0][i] == card->numbers[1][i] && card->numbers[0][i] == card->numbers[2][i] && card->numbers[0][i] == card->numbers[3][i] && card->numbers[0][i] == card->numbers[4][i]) {
            card->is_winner = 1;
            return;
        }
    }

    // Check rows
    for (int j = 0; j < 5; j++) {
        if (card->numbers[j][0] == card->numbers[j][1] && card->numbers[j][0] == card->numbers[j][2] && card->numbers[j][0] == card->numbers[j][3] && card->numbers[j][0] == card->numbers[j][4]) {
            card->is_winner = 1;
            return;
        }
    }

    // Check diagonals
    if (card->numbers[0][0] == card->numbers[1][1] && card->numbers[0][0] == card->numbers[2][2] && card->numbers[0][0] == card->numbers[3][3] && card->numbers[0][0] == card->numbers[4][4]) {
        card->is_winner = 1;
        return;
    }

    // If no winner, set is_winner to 0
    card->is_winner = 0;
}

int main() {
    BingoCard cards[MAX_NUM_BINGO_CARDS];
    int num_cards = MAX_NUM_BINGO_CARDS;

    // Generate bingo cards
    for (int i = 0; i < num_cards; i++) {
        generate_bingo_card(&cards[i]);
    }

    // Draw balls
    int balls[MAX_NUM_BALLS];
    for (int i = 0; i < MAX_NUM_BALLS; i++) {
        balls[i] = rand() % MAX_NUM_BALLS + 1;
    }

    // Check bingo for each card
    for (int i = 0; i < num_cards; i++) {
        check_bingo(&cards[i]);
    }

    // Print winners
    for (int i = 0; i < num_cards; i++) {
        if (cards[i].is_winner) {
            printf("Winner: Card %d\n", i + 1);
        }
    }

    return 0;
}