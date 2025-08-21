//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define BINGO  "BINGO!"

void print_card(int card[SIZE][SIZE]);
void generate_card(int card[SIZE][SIZE]);
void mark_number(int card[SIZE][SIZE], int number);
int check_bingo(int card[SIZE][SIZE]);

int main() {
    int card[SIZE][SIZE] = {0};
    int number, calls = 0;
    int bingo_flag = 0;

    srand(time(NULL)); // Seed random number generator

    generate_card(card);

    printf("Welcome to the Bingo Simulator!\n");
    print_card(card);

    while (!bingo_flag) {
        printf("Number drawn: ");
        number = rand() % 75 + 1; // Random number between 1 and 75
        calls++;
        printf("%d\n", number);

        mark_number(card, number);
        print_card(card);

        bingo_flag = check_bingo(card);
        
        if (bingo_flag) {
            printf("%s\n", BINGO);
            printf("It took %d calls to win!\n", calls);
        }
    }
    
    return 0;
}

void generate_card(int card[SIZE][SIZE]) {
    int num_count[76] = {0}; // 1-75, index 0 is unused
    int col_ranges[SIZE][2] = {
        {1, 15},
        {16, 30},
        {31, 45},
        {46, 60},
        {61, 75}
    };

    for (int col = 0; col < SIZE; col++) {
        for (int row = 0; row < SIZE; row++) {
            int num;
            do {
                // Generate a random number within the specified column range
                num = (rand() % (col_ranges[col][1] - col_ranges[col][0] + 1)) + col_ranges[col][0];
            } while (num_count[num] > 0); // Ensure it's unique
            
            num_count[num]++; // Mark number as used
            card[row][col] = num;
        }
    }
    // Free the center space
    card[SIZE / 2][SIZE / 2] = 0;
}

void print_card(int card[SIZE][SIZE]) {
    printf("\nBingo Card:\n");
    printf(" B   I   N   G   O\n");

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  "); // Mark the free space
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void mark_number(int card[SIZE][SIZE], int number) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number as crossed off
            }
        }
    }
}

int check_bingo(int card[SIZE][SIZE]) {
    // Check rows for bingo
    for (int row = 0; row < SIZE; row++) {
        int count = 0;
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == 0) {
                count++;
            }
        }
        if (count == SIZE) {
            return 1; // Bingo found in row
        }
    }

    // Check columns for bingo
    for (int col = 0; col < SIZE; col++) {
        int count = 0;
        for (int row = 0; row < SIZE; row++) {
            if (card[row][col] == 0) {
                count++;
            }
        }
        if (count == SIZE) {
            return 1; // Bingo found in column
        }
    }

    // Check diagonal (top-left to bottom-right)
    int diag_count1 = 0, diag_count2 = 0;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] == 0) {
            diag_count1++;
        }
        if (card[i][SIZE - 1 - i] == 0) {
            diag_count2++;
        }
    }
    if (diag_count1 == SIZE || diag_count2 == SIZE) {
        return 1; // Bingo found in diagonal
    }

    return 0; // No bingo found
}