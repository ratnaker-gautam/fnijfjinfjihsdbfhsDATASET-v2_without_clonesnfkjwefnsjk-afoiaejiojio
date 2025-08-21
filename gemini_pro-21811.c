//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMS 25
#define BINGO_WIN_LINES 12

typedef struct {
    int nums[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
    int wins;
} BingoCard;

void init_card(BingoCard *card) {
    int i, j;
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            card->nums[i][j] = (i * BINGO_SIZE) + j + 1;
            card->marked[i][j] = 0;
        }
    }
}

void print_card(BingoCard *card) {
    int i, j;
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            printf("%2d ", card->nums[i][j]);
        }
        printf("\n");
    }
}

void mark_num(BingoCard *card, int num) {
    int i, j;
    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            if (card->nums[i][j] == num) {
                card->marked[i][j] = 1;
            }
        }
    }
}

int check_win(BingoCard *card) {
    int i, j, k;
    int wins = 0;

    // Check rows
    for (i = 0; i < BINGO_SIZE; i++) {
        int row_win = 1;
        for (j = 0; j < BINGO_SIZE; j++) {
            if (!card->marked[i][j]) {
                row_win = 0;
                break;
            }
        }
        wins += row_win;
    }

    // Check columns
    for (j = 0; j < BINGO_SIZE; j++) {
        int col_win = 1;
        for (i = 0; i < BINGO_SIZE; i++) {
            if (!card->marked[i][j]) {
                col_win = 0;
                break;
            }
        }
        wins += col_win;
    }

    // Check diagonals
    int diag_win1 = 1;
    int diag_win2 = 1;
    for (i = 0; i < BINGO_SIZE; i++) {
        if (!card->marked[i][i]) {
            diag_win1 = 0;
        }
        if (!card->marked[i][BINGO_SIZE - 1 - i]) {
            diag_win2 = 0;
        }
    }
    wins += diag_win1 + diag_win2;

    return wins;
}

int main(void) {
    BingoCard card;
    int nums[BINGO_NUMS];
    int i, j;

    // Initialize random number generator
    srand(time(NULL));

    // Initialize bingo card and nums array
    init_card(&card);
    for (i = 0; i < BINGO_NUMS; i++) {
        nums[i] = i + 1;
    }

    // Shuffle nums array
    for (i = 0; i < BINGO_NUMS; i++) {
        int r = rand() % BINGO_NUMS;
        int tmp = nums[i];
        nums[i] = nums[r];
        nums[r] = tmp;
    }

    // Play bingo
    for (i = 0; i < BINGO_NUMS; i++) {
        // Mark number on card
        mark_num(&card, nums[i]);

        // Check for win
        card.wins = check_win(&card);
        if (card.wins >= BINGO_WIN_LINES) {
            break;
        }
    }

    // Print results
    printf("Bingo!\n");
    printf("Winning card:\n");
    print_card(&card);
    printf("Winning number: %d\n", nums[i]);
    printf("Number of wins: %d\n", card.wins);

    return 0;
}