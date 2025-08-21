//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_CARDS 25

// Define the Bingo Card
struct card {
    int numbers[NUM_ROWS][NUM_COLS];
    int marked[NUM_ROWS][NUM_COLS];
};

// Generate a random number
int generate_random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Check if the card has a bingo
int check_bingo(struct card *card) {
    // Check rows
    for (int i = 0; i < NUM_ROWS; i++) {
        int row_marked = 1;
        for (int j = 0; j < NUM_COLS; j++) {
            if (card->marked[i][j] == 0) {
                row_marked = 0;
                break;
            }
        }
        if (row_marked) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < NUM_COLS; i++) {
        int col_marked = 1;
        for (int j = 0; j < NUM_ROWS; j++) {
            if (card->marked[j][i] == 0) {
                col_marked = 0;
                break;
            }
        }
        if (col_marked) {
            return 1;
        }
    }

    return 0;
}

// Draw a card
void draw_card(struct card *card) {
    // Generate random numbers
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            card->numbers[i][j] = generate_random_number(1, 25);
            card->marked[i][j] = 0;
        }
    }
}

// Mark a number on the card
void mark_number(struct card *card, int number) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Print the card
void print_card(struct card *card) {
    printf("Card:\n");
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%2d ", card->numbers[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    // Initialize the card
    struct card card;
    draw_card(&card);

    // Play bingo
    int number = generate_random_number(1, 25);
    while (1) {
        printf("Number: %d\n", number);
        mark_number(&card, number);
        print_card(&card);
        if (check_bingo(&card)) {
            printf("Bingo! You win!\n");
            break;
        }
        number = generate_random_number(1, 25);
    }

    return 0;
}