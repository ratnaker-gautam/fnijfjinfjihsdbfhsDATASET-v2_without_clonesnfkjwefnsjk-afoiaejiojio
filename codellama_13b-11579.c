//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BINGO_CARDS 100
#define MAX_BINGO_NUMBERS 25

// Structure to represent a bingo card
typedef struct {
    int numbers[MAX_BINGO_NUMBERS];
    int marked[MAX_BINGO_NUMBERS];
} bingo_card_t;

// Function to print a bingo card
void print_bingo_card(bingo_card_t* card) {
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        if (card->marked[i]) {
            printf("X");
        } else {
            printf("%d", card->numbers[i]);
        }
        printf(" ");
    }
    printf("\n");
}

// Function to mark a number on a bingo card
void mark_number(bingo_card_t* card, int number) {
    for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
        if (card->numbers[i] == number) {
            card->marked[i] = 1;
        }
    }
}

// Function to check if a bingo card has won
int check_bingo(bingo_card_t* card) {
    int row = 0;
    int col = 0;
    int diag = 0;

    // Check rows
    for (int i = 0; i < MAX_BINGO_NUMBERS; i += 5) {
        row = 1;
        for (int j = i; j < i + 5; j++) {
            if (!card->marked[j]) {
                row = 0;
                break;
            }
        }
        if (row) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < MAX_BINGO_NUMBERS; i += 5) {
        col = 1;
        for (int j = i; j < i + 5; j++) {
            if (!card->marked[j]) {
                col = 0;
                break;
            }
        }
        if (col) {
            return 1;
        }
    }

    // Check diagonals
    diag = 1;
    for (int i = 0; i < MAX_BINGO_NUMBERS; i += 5) {
        if (!card->marked[i]) {
            diag = 0;
            break;
        }
    }
    if (diag) {
        return 1;
    }

    diag = 1;
    for (int i = 4; i < MAX_BINGO_NUMBERS; i += 5) {
        if (!card->marked[i]) {
            diag = 0;
            break;
        }
    }
    if (diag) {
        return 1;
    }

    return 0;
}

// Function to play a game of bingo
void play_bingo() {
    int cards[MAX_BINGO_CARDS][MAX_BINGO_NUMBERS];
    int drawn_numbers[MAX_BINGO_NUMBERS];
    int drawn_number;
    int i, j;

    // Generate bingo cards
    for (i = 0; i < MAX_BINGO_CARDS; i++) {
        for (j = 0; j < MAX_BINGO_NUMBERS; j++) {
            cards[i][j] = j + 1;
        }
    }

    // Shuffle bingo cards
    srand(time(NULL));
    for (i = 0; i < MAX_BINGO_CARDS; i++) {
        int swap_card = rand() % MAX_BINGO_CARDS;
        int swap_number = rand() % MAX_BINGO_NUMBERS;
        int temp = cards[i][swap_number];
        cards[i][swap_number] = cards[swap_card][swap_number];
        cards[swap_card][swap_number] = temp;
    }

    // Draw numbers
    for (i = 0; i < MAX_BINGO_NUMBERS; i++) {
        drawn_numbers[i] = rand() % MAX_BINGO_NUMBERS + 1;
    }

    // Print bingo cards
    for (i = 0; i < MAX_BINGO_CARDS; i++) {
        print_bingo_card(&cards[i]);
    }

    // Mark numbers on bingo cards
    for (i = 0; i < MAX_BINGO_NUMBERS; i++) {
        drawn_number = drawn_numbers[i];
        for (j = 0; j < MAX_BINGO_CARDS; j++) {
            mark_number(&cards[j], drawn_number);
        }
    }

    // Check for winners
    for (i = 0; i < MAX_BINGO_CARDS; i++) {
        if (check_bingo(&cards[i])) {
            printf("Player %d wins!\n", i + 1);
        }
    }
}

int main() {
    play_bingo();
    return 0;
}