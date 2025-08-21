//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: brave
// C Bingo Simulator Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 10
#define NUM_ROWS 5
#define NUM_COLS 5

// Function to generate a random number between 1 and 75
int get_random_number(int max) {
    return rand() % (max + 1);
}

// Function to create a bingo card
void create_card(int card[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            card[i][j] = get_random_number(75);
        }
    }
}

// Function to check if a number is on a card
int is_on_card(int card[NUM_ROWS][NUM_COLS], int num) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (card[i][j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to check if a row is on a card
int is_row_on_card(int card[NUM_ROWS][NUM_COLS], int row) {
    for (int i = 0; i < NUM_COLS; i++) {
        if (card[row][i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a column is on a card
int is_column_on_card(int card[NUM_ROWS][NUM_COLS], int col) {
    for (int i = 0; i < NUM_ROWS; i++) {
        if (card[i][col] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a diagonal is on a card
int is_diagonal_on_card(int card[NUM_ROWS][NUM_COLS], int row, int col) {
    for (int i = 0; i < NUM_ROWS; i++) {
        if (card[i][i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a card has bingo
int has_bingo(int card[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        if (is_row_on_card(card, i)) {
            return 1;
        }
    }

    for (int i = 0; i < NUM_COLS; i++) {
        if (is_column_on_card(card, i)) {
            return 1;
        }
    }

    if (is_diagonal_on_card(card, 0, 0)) {
        return 1;
    }

    if (is_diagonal_on_card(card, 4, 4)) {
        return 1;
    }

    return 0;
}

// Function to check if a number is on a card and mark it if it is
void mark_number(int card[NUM_ROWS][NUM_COLS], int num) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (card[i][j] == num) {
                card[i][j] = 0;
                return;
            }
        }
    }
}

// Function to print a card
void print_card(int card[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Create a bingo card
    int card[NUM_ROWS][NUM_COLS];
    create_card(card);

    // Print the card
    print_card(card);

    // Check if the card has bingo
    if (has_bingo(card)) {
        printf("Bingo!\n");
    } else {
        printf("No bingo.\n");
    }

    // Mark a number on the card
    mark_number(card, 25);

    // Print the card again
    print_card(card);

    return 0;
}