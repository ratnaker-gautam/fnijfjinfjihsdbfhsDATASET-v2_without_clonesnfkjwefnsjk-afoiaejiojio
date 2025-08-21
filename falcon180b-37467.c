//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_BINGO_CARDS 10

void print_card(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void generate_card(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

void mark_card(int card[MAX_ROWS][MAX_COLS], int num) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            if (card[i][j] == num) {
                card[i][j] = -1;
            }
        }
    }
}

int check_bingo(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        if (all_marked(card, i, 0)) {
            return 1;
        }
    }
    for (i = 0; i < MAX_COLS; i++) {
        if (all_marked(card, 0, i)) {
            return 1;
        }
    }
    if (all_marked(card, 0, 0)) {
        return 1;
    }
    if (all_marked(card, MAX_ROWS - 1, MAX_COLS - 1)) {
        return 1;
    }
    return 0;
}

int all_marked(int card[MAX_ROWS][MAX_COLS], int row, int col) {
    int i, j;
    for (i = row; i < row + MAX_ROWS; i++) {
        for (j = col; j < col + MAX_COLS; j++) {
            if (card[i][j] >= 0) {
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int bingo_cards[MAX_BINGO_CARDS][MAX_ROWS][MAX_COLS];
    int i, j, k;
    for (i = 0; i < MAX_BINGO_CARDS; i++) {
        for (j = 0; j < MAX_ROWS; j++) {
            for (k = 0; k < MAX_COLS; k++) {
                generate_card(bingo_cards[i][j]);
            }
        }
    }
    int num;
    int found_bingo = 0;
    while (!found_bingo) {
        printf("Enter a number between 1 and 15: ");
        scanf("%d", &num);
        int card_index = rand() % MAX_BINGO_CARDS;
        mark_card(bingo_cards[card_index][0], num);
        if (check_bingo(bingo_cards[card_index][0])) {
            found_bingo = 1;
            printf("Bingo!\n");
            print_card(bingo_cards[card_index][0]);
        }
    }
    return 0;
}