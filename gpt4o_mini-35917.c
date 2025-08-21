//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 4
#define COLS 4
#define TOTAL_CARDS (ROWS * COLS)

char board[ROWS][COLS];
char revealed[ROWS][COLS];
int card_count = 8; // Number of unique cards

void initialize_board() {
    char cards[] = {'A', 'A', 'B', 'B', 'C', 'C', 'D', 'D', 'E', 'E', 'F', 'F', 'G', 'G', 'H', 'H'};
    for (int i = 0; i < TOTAL_CARDS; i++) {
        int j = rand() % (TOTAL_CARDS - i);
        board[i / COLS][i % COLS] = cards[j];
        cards[j] = cards[TOTAL_CARDS - 1 - i]; // Swap to avoid duplicates
    }
}

void display_board() {
    printf("   ");
    for (int j = 0; j < COLS; j++)
        printf(" %d ", j);
    printf("\n");

    for (int i = 0; i < ROWS; i++) {
        printf("%d  ", i);
        for (int j = 0; j < COLS; j++) {
            if (revealed[i][j])
                printf(" %c ", board[i][j]);
            else
                printf(" * ");
        }
        printf("\n");
    }
}

int check_match(int row1, int col1, int row2, int col2) {
    return (board[row1][col1] == board[row2][col2]);
}

int main() {
    srand(time(0));
    initialize_board();
    memset(revealed, 0, sizeof(revealed));
    int pairs_found = 0;

    while (pairs_found < card_count) {
        display_board();
        
        int first_row, first_col, second_row, second_col;

        printf("Select first card (row, col): ");
        scanf("%d %d", &first_row, &first_col);
        if (revealed[first_row][first_col]) {
            printf("Card already revealed! Try again.\n");
            continue;
        }

        revealed[first_row][first_col] = 1; // Reveal first card
        display_board();

        printf("Select second card (row, col): ");
        scanf("%d %d", &second_row, &second_col);
        if (revealed[second_row][second_col] || (first_row == second_row && first_col == second_col)) {
            printf("Card already revealed or same card selected! Try again.\n");
            revealed[first_row][first_col] = 0; // Hide first card again
            continue;
        }

        revealed[second_row][second_col] = 1; // Reveal second card
        display_board();

        if (check_match(first_row, first_col, second_row, second_col)) {
            printf("It's a match!\n");
            pairs_found++;
        } else {
            printf("Not a match. Hiding cards.\n");
            revealed[first_row][first_col] = 0;
            revealed[second_row][second_col] = 0;
        }

        printf("\n");
    }

    printf("Congratulations! You've found all pairs!\n");
    return 0;
}