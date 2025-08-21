//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initialize_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int col[5][15] = {0};  // To hold the numbers for each column

    // Fill the card columns based on B-I-N-G-O rules
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < 15; j++) {
            if ((i == 0 && j < 15) || (i == 1 && j < 15) || (i == 2 && j < 15) || 
                (i == 3 && j < 15) || (i == 4 && j < 10)) {
                col[i][j] = j + (i * 15) + 1;
            }
        }
    }

    // Randomly select numbers for each column in the bingo card
    for (int i = 0; i < BINGO_SIZE; i++) {
        int selected[5] = {0}; // To make sure we don't duplicate numbers in the same column
        while (selected[i] < 5) {
            int rand_num = rand() % 15; 
            if (col[i][rand_num] != 0) {
                card[i][selected[i]] = col[i][rand_num];
                selected[i]++;
                col[i][rand_num] = 0; // Mark number as used
            }
        }
    }

    card[2][2] = 0; // Free space in the center
}

void print_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[j][i] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[j][i]);
            }
        }
        printf("\n");
    }
}

bool check_bingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool row_bingo = true;
        bool col_bingo = true;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0) row_bingo = false;  // Check rows
            if (card[j][i] != 0) col_bingo = false;  // Check columns
        }
        if (row_bingo || col_bingo) return true;
    }

    // Check diagonals
    bool diag1_bingo = true;
    bool diag2_bingo = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) diag1_bingo = false;
        if (card[i][BINGO_SIZE - i - 1] != 0) diag2_bingo = false;
    }
    return diag1_bingo || diag2_bingo;
}

void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark the number as called
                return;
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int bingo_card[BINGO_SIZE][BINGO_SIZE] = {0};
    initialize_bingo_card(bingo_card);
    
    printf("Your Bingo Card:\n");
    print_bingo_card(bingo_card);

    int called_numbers[MAX_NUMBER] = {0};
    int total_called = 0;

    while (1) {
        if (total_called == MAX_NUMBER) {
            printf("All numbers have been drawn. Ending the game.\n");
            break;
        }

        int drawn_number;
        do {
            drawn_number = rand() % MAX_NUMBER + 1; // Draw number between 1 to 75
        } while (called_numbers[drawn_number]);

        called_numbers[drawn_number] = 1; // Mark this number as having been called
        total_called++;

        printf("Number drawn: %d\n", drawn_number);
        mark_number(bingo_card, drawn_number);
        print_bingo_card(bingo_card);

        if (check_bingo(bingo_card)) {
            printf("BINGO! You've won!\n");
            break;
        }
        
        // Simple delay for demonstration
        printf("Press Enter to continue to the next draw...");
        getchar();
    }

    return 0;
}