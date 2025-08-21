//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define NUM_BINGO_CARDS 100

void generate_bingo_card(int card[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

void print_bingo_card(int card[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int check_bingo(int card[ROWS][COLS], int num) {
    int i, j, count = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (card[i][j] == num) {
                count++;
            }
        }
    }
    if (count == 5) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));
    int bingo_cards[NUM_BINGO_CARDS][ROWS][COLS];
    int i, j, k;
    for (i = 0; i < NUM_BINGO_CARDS; i++) {
        for (j = 0; j < ROWS; j++) {
            for (k = 0; k < COLS; k++) {
                generate_bingo_card(bingo_cards[i][j]);
            }
        }
    }
    int num = 1;
    while (1) {
        for (i = 0; i < NUM_BINGO_CARDS; i++) {
            print_bingo_card(bingo_cards[i][0]);
        }
        printf("Number called: %d\n", num);
        for (i = 0; i < NUM_BINGO_CARDS; i++) {
            if (check_bingo(bingo_cards[i][0], num)) {
                printf("Bingo! Player %d wins!\n", i+1);
                break;
            }
        }
        num++;
        if (num > 75) {
            break;
        }
    }
    return 0;
}