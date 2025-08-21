//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define TOTAL_CARDS (ROWS * COLS)

void initialize_board(int board[ROWS][COLS], int revealed[ROWS][COLS]) {
    int numbers[TOTAL_CARDS];
    for (int i = 0; i < TOTAL_CARDS; i++) {
        numbers[i] = i / 2 + 1; // Fill with pairs: 1, 1, 2, 2, ..., 8, 8
    }

    // Shuffle the numbers
    for (int i = TOTAL_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Initialize board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = numbers[i * COLS + j];
            revealed[i][j] = 0; // Not revealed
        }
    }
}

void print_board(int board[ROWS][COLS], int revealed[ROWS][COLS]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (revealed[i][j]) {
                printf("%d\t", board[i][j]);
            } else {
                printf("X\t"); // Hidden card
            }
        }
        printf("\n");
    }
}

int check_match(int first, int second) {
    return first == second;
}

int game_won(int revealed[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (!revealed[i][j]) {
                return 0; // Game not won
            }
        }
    }
    return 1; // Game won
}

void play_game() {
    int board[ROWS][COLS], revealed[ROWS][COLS];
    initialize_board(board, revealed);
    int total_moves = 0;

    while (!game_won(revealed)) {
        print_board(board, revealed);
        int first_row, first_col, second_row, second_col;

        printf("Select first card (row and column) (0-3 0-3): ");
        scanf("%d %d", &first_row, &first_col);
        if (revealed[first_row][first_col]) {
            printf("Card already revealed! Try again.\n");
            continue;
        }

        revealed[first_row][first_col] = 1; // Mark as revealed
        print_board(board, revealed);
        
        printf("Select second card (row and column) (0-3 0-3): ");
        scanf("%d %d", &second_row, &second_col);
        if (revealed[second_row][second_col]) {
            printf("Card already revealed! Try again.\n");
            revealed[first_row][first_col] = 0; // Unmark first card
            continue;
        }

        revealed[second_row][second_col] = 1; // Mark as revealed
        print_board(board, revealed);

        if (check_match(board[first_row][first_col], board[second_row][second_col])) {
            printf("It's a match!\n");
        } else {
            printf("Not a match! Try again.\n");
            // Hide the cards again
            revealed[first_row][first_col] = 0;
            revealed[second_row][second_col] = 0;
        }
        total_moves++;
    }

    printf("Congratulations! You've won the game in %d moves!\n", total_moves);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    printf("Welcome to the Memory Game!\n");
    printf("Match all pairs of cards to win!\n");
    play_game();
    return 0;
}