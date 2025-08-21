//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initialize_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUMBER + 1] = {0}; // To track drawn numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        int start = col * 15 + 1; // B: 1-15, I: 16-30, N: 31-45, G: 46-60, O: 61-75
        for (int row = 0; row < BINGO_SIZE; row++) {
            int number;
            do {
                number = rand() % 15 + start;
            } while (numbers[number]); // Ensure unique numbers in the column
            numbers[number] = 1; // Mark the number as chosen
            card[row][col] = number; 
        }
    }
    card[2][2] = 0; // Free space in the middle
}

void print_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nB     I     N     G     O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *   "); // Represent the free space
            } else {
                printf("%-5d ", card[row][col]); // Print number
            }
        }
        printf("\n");
    }
}

int check_bingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows
    for (int row = 0; row < BINGO_SIZE; row++) {
        int count = 0;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == -1) {
                count++;
            }
        }
        if (count == BINGO_SIZE) return 1; // Bingo!
    }

    // Check columns
    for (int col = 0; col < BINGO_SIZE; col++) {
        int count = 0;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] == -1) {
                count++;
            }
        }
        if (count == BINGO_SIZE) return 1; // Bingo!
    }

    // Check diagonals
    int diagonal1 = 0, diagonal2 = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] == -1) diagonal1++;
        if (card[i][BINGO_SIZE - 1 - i] == -1) diagonal2++;
    }
    if (diagonal1 == BINGO_SIZE || diagonal2 == BINGO_SIZE) return 1; // Bingo!

    return 0;
}

void draw_number(int *drawn_number) {
    *drawn_number = rand() % MAX_NUMBER + 1; // Draw a number from 1 to 75
}

void mark_card(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = -1; // Mark the number as drawn
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    int bingo_card[BINGO_SIZE][BINGO_SIZE];
    initialize_card(bingo_card);
    print_card(bingo_card);

    int drawn_number;
    int rounds = 0;
    printf("\nLet the games begin! Drawing numbers...\n");

    while (1) {
        draw_number(&drawn_number);
        printf("Drawn number: %d\n", drawn_number);
        mark_card(bingo_card, drawn_number);
        print_card(bingo_card);
        rounds++;

        if (check_bingo(bingo_card)) {
            printf("\nBINGO!!! You won after %d rounds!\n", rounds);
            break;
        }
    }

    return 0;
}