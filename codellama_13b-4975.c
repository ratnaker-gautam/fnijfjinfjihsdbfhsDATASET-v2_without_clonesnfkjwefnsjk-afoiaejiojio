//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: intelligent
// Bingo Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the number of rows and columns of the bingo card
#define ROWS 5
#define COLS 5

// define the number of bingo cards
#define NUM_CARDS 5

// define the bingo card data structure
typedef struct {
    int data[ROWS][COLS];
} Card;

// define the bingo card state data structure
typedef struct {
    int row[ROWS];
    int col[COLS];
} CardState;

// generate a random number between 1 and 75 (the number of possible bingo numbers)
int generate_number() {
    return rand() % 75 + 1;
}

// generate a random bingo card
Card generate_card() {
    Card card;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            card.data[i][j] = generate_number();
        }
    }
    return card;
}

// print a bingo card
void print_card(Card card) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", card.data[i][j]);
        }
        printf("\n");
    }
}

// check if a number is on a bingo card
int is_on_card(Card card, int number) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (card.data[i][j] == number) {
                return 1;
            }
        }
    }
    return 0;
}

// check if a card has a bingo
int has_bingo(Card card, CardState card_state) {
    // check rows
    for (int i = 0; i < ROWS; i++) {
        int row_sum = 0;
        for (int j = 0; j < COLS; j++) {
            if (card_state.row[i] == 1) {
                row_sum++;
            }
        }
        if (row_sum == COLS) {
            return 1;
        }
    }

    // check columns
    for (int i = 0; i < COLS; i++) {
        int col_sum = 0;
        for (int j = 0; j < ROWS; j++) {
            if (card_state.col[i] == 1) {
                col_sum++;
            }
        }
        if (col_sum == ROWS) {
            return 1;
        }
    }

    // check diagonals
    int diag_sum = 0;
    for (int i = 0; i < ROWS; i++) {
        if (card_state.row[i] == 1 && card_state.col[i] == 1) {
            diag_sum++;
        }
    }
    if (diag_sum == ROWS) {
        return 1;
    }

    return 0;
}

int main() {
    // generate the bingo cards
    Card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        cards[i] = generate_card();
    }

    // print the bingo cards
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("Bingo Card %d:\n", i + 1);
        print_card(cards[i]);
        printf("\n");
    }

    // simulate bingo
    CardState card_states[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        card_states[i].row[0] = 0;
        card_states[i].row[1] = 0;
        card_states[i].row[2] = 0;
        card_states[i].row[3] = 0;
        card_states[i].row[4] = 0;
        card_states[i].col[0] = 0;
        card_states[i].col[1] = 0;
        card_states[i].col[2] = 0;
        card_states[i].col[3] = 0;
        card_states[i].col[4] = 0;
    }

    // randomly generate bingo numbers
    int numbers[75];
    for (int i = 0; i < 75; i++) {
        numbers[i] = generate_number();
    }

    // simulate bingo
    for (int i = 0; i < 75; i++) {
        int number = numbers[i];
        for (int j = 0; j < NUM_CARDS; j++) {
            if (is_on_card(cards[j], number)) {
                if (j == 0) {
                    printf("Bingo! Number %d is on card %d\n", number, j + 1);
                }
                card_states[j].row[i / COLS] = 1;
                card_states[j].col[i % COLS] = 1;
            }
        }
    }

    // check for bingo
    for (int i = 0; i < NUM_CARDS; i++) {
        if (has_bingo(cards[i], card_states[i])) {
            printf("Card %d has bingo!\n", i + 1);
        }
    }

    return 0;
}