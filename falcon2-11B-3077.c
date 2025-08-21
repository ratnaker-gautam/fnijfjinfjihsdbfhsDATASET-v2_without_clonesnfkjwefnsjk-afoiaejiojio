//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BINGO_NUMBERS 30
#define MAX_BINGO_CARD_SIZE 5

typedef struct {
    char* card[MAX_BINGO_CARD_SIZE];
    int marks[MAX_BINGO_CARD_SIZE][MAX_BINGO_NUMBERS];
} BingoCard;

BingoCard create_bingo_card(int card_size) {
    BingoCard card;
    memset(card.card, '\0', sizeof(card.card));
    memset(card.marks, 0, sizeof(card.marks));
    card.card[0] = "B1";
    card.card[1] = "B2";
    card.card[2] = "B3";
    card.card[3] = "B4";
    card.card[4] = "B5";
    for (int i = 0; i < card_size; i++) {
        card.marks[i][0] = 1;
    }
    return card;
}

void print_bingo_card(BingoCard card) {
    for (int i = 0; i < MAX_BINGO_CARD_SIZE; i++) {
        printf("%s ", card.card[i]);
    }
    printf("\n");
}

void mark_bingo_number(BingoCard* card, int number, int row, int col) {
    if (card->marks[row][number] == 0) {
        card->marks[row][number] = 1;
        printf("Marked %s on %s row, %s column\n", card->card[col], card->card[row], card->card[col]);
    } else {
        printf("Number %d already marked on %s row, %s column\n", number, card->card[row], card->card[col]);
    }
}

int main() {
    srand(time(NULL));
    int card_size = MAX_BINGO_CARD_SIZE;
    BingoCard card = create_bingo_card(card_size);
    printf("Generated Bingo Card:\n");
    print_bingo_card(card);
    for (int i = 0; i < card_size; i++) {
        for (int j = 0; j < card_size; j++) {
            int number = rand() % MAX_BINGO_NUMBERS;
            mark_bingo_number(&card, number, i, j);
        }
    }
    printf("\n\nBingo Card after marking numbers:\n");
    print_bingo_card(card);
    return 0;
}