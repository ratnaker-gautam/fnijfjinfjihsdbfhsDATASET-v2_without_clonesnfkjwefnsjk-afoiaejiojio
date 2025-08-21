//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 75
#define BINGO_CARD_SIZE 5
#define NUM_CARDS 5

// Function prototypes
void generate_numbers(int *numbers, int size);
void print_card(int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE]);
void mark_number(int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE], int number);
int check_bingo(int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE]);

int main() {
    int bingo_numbers[MAX_NUM] = {0};
    int bingo_card[BINGO_CARD_SIZE][BINGO_CARD_SIZE] = {0};
    int called_count = 0;
    int round_count = 0;
    
    // Seed random number generator
    srand(time(NULL));
    
    // Generate bingo numbers
    generate_numbers(bingo_numbers, MAX_NUM);
    
    // Create a bingo card
    for (int i = 0; i < BINGO_CARD_SIZE; ++i) {
        for (int j = 0; j < BINGO_CARD_SIZE; ++j) {
            if (i == 2 && j == 2) {
                bingo_card[i][j] = 0;  // Free space in the middle
            } else {
                bingo_card[i][j] = rand() % 15 + (j * 15) + 1;  // Generate unique numbers for each column
            }
        }
    }

    printf("Your Bingo Card:\n");
    print_card(bingo_card);
    
    printf("\nStarting Bingo!\n");

    while (1) {
        int number_called = bingo_numbers[round_count];
        printf("Number called: %d\n", number_called);
        mark_number(bingo_card, number_called);
        
        if (check_bingo(bingo_card)) {
            printf("Bingo! You win!\n");
            break;
        }
        
        called_count++;
        round_count++;
        if (round_count >= MAX_NUM) {
            printf("All numbers called. No more Bingo.\n");
            break;
        }
    }

    printf("\nFinal Bingo Card:\n");
    print_card(bingo_card);
    return 0;
}

void generate_numbers(int *numbers, int size) {
    for (int i = 0; i < size; ++i) {
        numbers[i] = i + 1;  // Fill numbers 1 to size
    }
    
    // Shuffle the numbers
    for (int i = 0; i < size; ++i) {
        int j = rand() % size;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
}

void print_card(int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE]) {
    for (int i = 0; i < BINGO_CARD_SIZE; ++i) {
        for (int j = 0; j < BINGO_CARD_SIZE; ++j) {
            if (card[i][j] == 0) {
                printf(" *  ");  // Free space
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void mark_number(int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE], int number) {
    for (int i = 0; i < BINGO_CARD_SIZE; ++i) {
        for (int j = 0; j < BINGO_CARD_SIZE; ++j) {
            if (card[i][j] == number) {
                card[i][j] = 0;  // Mark the number
            }
        }
    }
}

int check_bingo(int card[BINGO_CARD_SIZE][BINGO_CARD_SIZE]) {
    // Check rows
    for (int i = 0; i < BINGO_CARD_SIZE; ++i) {
        int row_check = 1;
        for (int j = 0; j < BINGO_CARD_SIZE; ++j) {
            if (card[i][j] != 0) {
                row_check = 0;
                break;
            }
        }
        if (row_check) return 1;  // Bingo found
    }

    // Check columns
    for (int j = 0; j < BINGO_CARD_SIZE; ++j) {
        int col_check = 1;
        for (int i = 0; i < BINGO_CARD_SIZE; ++i) {
            if (card[i][j] != 0) {
                col_check = 0;
                break;
            }
        }
        if (col_check) return 1;  // Bingo found
    }

    // Check diagonals
    int diag1_check = 1, diag2_check = 1;
    for (int i = 0; i < BINGO_CARD_SIZE; ++i) {
        if (card[i][i] != 0) diag1_check = 0;
        if (card[i][BINGO_CARD_SIZE - 1 - i] != 0) diag2_check = 0;
    }
    
    return (diag1_check || diag2_check);  // Return if either diagonal has bingo
}