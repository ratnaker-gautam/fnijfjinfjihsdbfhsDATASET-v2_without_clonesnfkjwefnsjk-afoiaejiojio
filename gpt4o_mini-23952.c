//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Bingo card structure
typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

// Function to initialize the bingo card with random numbers
void init_bingo_card(BingoCard *card) {
    int used[MAX_NUMBER + 1] = {0}; // Track used numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        int start = col * 15 + 1;
        int end = start + 14;
        int count = 0;

        while (count < BINGO_SIZE) {
            int num = rand() % (end - start + 1) + start;
            if (!used[num]) {
                card->numbers[count][col] = num;
                used[num] = 1;
                count++;
            }
        }
    }
    card->numbers[2][2] = 0; // Free space in the center
    card->marked[2][2] = true;
}

// Function to print the bingo card
void print_bingo_card(BingoCard *card) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[i][j]) {
                printf(" *  ");
            } else if (card->numbers[i][j] == 0) {
                printf("    ");
            } else {
                printf("%-3d ", card->numbers[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to mark a number on the bingo card
void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = true;
                return;
            }
        }
    }
}

// Function to check for a bingo
bool check_bingo(BingoCard *card) {
    // Check rows
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool row_bingo = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (!card->marked[i][j]) {
                row_bingo = false;
                break;
            }
        }
        if (row_bingo) return true;
    }

    // Check columns
    for (int j = 0; j < BINGO_SIZE; j++) {
        bool col_bingo = true;
        for (int i = 0; i < BINGO_SIZE; i++) {
            if (!card->marked[i][j]) {
                col_bingo = false;
                break;
            }
        }
        if (col_bingo) return true;
    }

    // Check diagonals
    bool diag_bingo1 = true, diag_bingo2 = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!card->marked[i][i]) diag_bingo1 = false;
        if (!card->marked[i][BINGO_SIZE - 1 - i]) diag_bingo2 = false;
    }
    
    return diag_bingo1 || diag_bingo2;
}

// Function to simulate calling bingo numbers
void call_numbers(BingoCard *card) {
    int called_numbers[MAX_NUMBER + 1] = {0};
    int call_count = 0;

    while (true) {
        int number = rand() % MAX_NUMBER + 1;
        if (!called_numbers[number]) {
            called_numbers[number] = 1; // Mark this number as called
            printf("Called number: %d\n", number);
            mark_number(card, number);
            print_bingo_card(card);
            call_count++;

            if (check_bingo(card)) {
                printf("Bingo after %d calls!\n", call_count);
                break;
            }
        }
    }
}

// Main function to run the bingo simulator
int main() {
    srand(time(NULL)); // Seed random number generator

    BingoCard card;
    init_bingo_card(&card);
    printf("Initial Bingo Card:\n");
    print_bingo_card(&card);
    
    printf("\nLet's start the Bingo game!\n");
    call_numbers(&card);

    return 0;
}