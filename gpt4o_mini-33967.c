//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5 // Bingo grid size
#define TOTAL_NUMBERS 75 // Total numbers in Bingo
#define DRAW_COUNT 10 // Number of balls drawn

typedef struct {
    int numbers[SIZE][SIZE];
    bool marked[SIZE][SIZE];
} BingoCard;

// Function declarations
void initialize_card(BingoCard *card);
void print_card(BingoCard card);
void draw_numbers(int *draws);
void mark_card(BingoCard *card, int drawn_number);
bool check_bingo(BingoCard card);
void simulate_bingo_game();

int main() {
    srand(time(NULL)); // Seed random number generator
    simulate_bingo_game();
    return 0;
}

void initialize_card(BingoCard *card) {
    // Initialize Bingo card with random unique numbers
    int num, row, col;
    bool unique;

    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            do {
                unique = true;
                num = (rand() % TOTAL_NUMBERS) + 1; // Random number between 1 and 75

                // Check for unique number in the card
                for (int r = 0; r < SIZE; r++) {
                    for (int c = 0; c < SIZE; c++) {
                        if (card->numbers[r][c] == num) {
                            unique = false;
                        }
                    }
                }
            } while (!unique);

            card->numbers[row][col] = num;
            card->marked[row][col] = false; // Initialize marked array
        }
    }
}

void print_card(BingoCard card) {
    printf("Bingo Card:\n");
    printf("-----------------------------------\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card.marked[row][col]) {
                printf("[*%2d*] ", card.numbers[row][col]); // Marked number
            } else {
                printf(" [%2d]  ", card.numbers[row][col]); // Unmarked number
            }
        }
        printf("\n");
    }
    printf("-----------------------------------\n");
}

void draw_numbers(int *draws) {
    int num, unique;
    for (int i = 0; i < DRAW_COUNT; i++) {
        do {
            unique = true;
            num = (rand() % TOTAL_NUMBERS) + 1;

            // Check for unique drawn number
            for (int j = 0; j < i; j++) {
                if (draws[j] == num) {
                    unique = false;
                }
            }
        } while (!unique);
        draws[i] = num;
    }
}

void mark_card(BingoCard *card, int drawn_number) {
    // Mark the number on the Bingo card if it exists
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card->numbers[row][col] == drawn_number) {
                card->marked[row][col] = true;
            }
        }
    }
}

bool check_bingo(BingoCard card) {
    // Check rows for Bingo
    for (int row = 0; row < SIZE; row++) {
        bool row_bingo = true;
        for (int col = 0; col < SIZE; col++) {
            if (!card.marked[row][col]) {
                row_bingo = false;
                break;
            }
        }
        if (row_bingo) return true;
    }

    // Check columns for Bingo
    for (int col = 0; col < SIZE; col++) {
        bool col_bingo = true;
        for (int row = 0; row < SIZE; row++) {
            if (!card.marked[row][col]) {
                col_bingo = false;
                break;
            }
        }
        if (col_bingo) return true;
    }

    // Check diagonals for Bingo
    bool diag_bingo1 = true, diag_bingo2 = true;
    for (int i = 0; i < SIZE; i++) {
        if (!card.marked[i][i]) {
            diag_bingo1 = false;
        }
        if (!card.marked[i][SIZE - 1 - i]) {
            diag_bingo2 = false;
        }
    }
    
    return diag_bingo1 || diag_bingo2;
}

void simulate_bingo_game() {
    BingoCard player_card;
    int drawn_numbers[DRAW_COUNT];

    // Initialize a Bingo card
    initialize_card(&player_card);
    print_card(player_card);

    // Draw numbers and mark on the Bingo card
    draw_numbers(drawn_numbers);
    
    printf("Drawn Numbers:\n");
    for (int i = 0; i < DRAW_COUNT; i++) {
        printf("%d ", drawn_numbers[i]);
    }
    printf("\n\n");

    for (int i = 0; i < DRAW_COUNT; i++) {
        mark_card(&player_card, drawn_numbers[i]);
        print_card(player_card);
        if (check_bingo(player_card)) {
            printf("Bingo! You have won!\n");
            return;
        }
    }

    printf("No Bingo. Better luck next time!\n");
}