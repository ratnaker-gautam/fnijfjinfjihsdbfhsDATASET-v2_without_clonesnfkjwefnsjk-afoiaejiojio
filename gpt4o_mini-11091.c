//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5

enum {
    B_COLUMN,
    I_COLUMN,
    N_COLUMN,
    G_COLUMN,
    O_COLUMN,
    TOTAL_COLUMNS
};

const int COLUMN_RANGES[TOTAL_COLUMNS][2] = {
    {1, 15},    // B column (1-15)
    {16, 30},   // I column (16-30)
    {31, 45},   // N column (31-45)
    {46, 60},   // G column (46-60)
    {61, 75}    // O column (61-75)
};

typedef struct BingoCard {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initialize_card(BingoCard *card) {
    int used_numbers[76] = {0}; // Track numbers already used (1-75)
    
    for (int col = 0; col < TOTAL_COLUMNS; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            int new_number;
            do {
                new_number = rand() % (COLUMN_RANGES[col][1] - COLUMN_RANGES[col][0] + 1) + COLUMN_RANGES[col][0];
            } while (used_numbers[new_number] || (col == N_COLUMN && row == 2 && new_number == 0));
            card->numbers[row][col] = new_number;
            used_numbers[new_number] = 1;
            // Mark the number as not marked
            card->marked[row][col] = 0; 
        }
    }
    // Free space in the center
    card->numbers[2][2] = 0;
    card->marked[2][2] = 1;
}

void print_card(const BingoCard *card) {
    printf("\nB   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (col == 2 && row == 2) {
                printf(" *  "); // Free space
            } else {
                printf("%2d  ", card->numbers[row][col]);
            }
        }
        printf("\n");
    }
}

void mark_number(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == number) {
                card->marked[row][col] = 1; // Mark the number
                break;
            }
        }
    }
}

int check_bingo(const BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->marked[i][0] + card->marked[i][1] + card->marked[i][2] + card->marked[i][3] + card->marked[i][4] == BINGO_SIZE ||
            card->marked[0][i] + card->marked[1][i] + card->marked[2][i] + card->marked[3][i] + card->marked[4][i] == BINGO_SIZE) {
            return 1; // Bingo found
        }
    }
    
    // Check diagonals
    if (card->marked[0][0] + card->marked[1][1] + card->marked[2][2] + card->marked[3][3] + card->marked[4][4] == BINGO_SIZE ||
        card->marked[0][4] + card->marked[1][3] + card->marked[2][2] + card->marked[3][1] + card->marked[4][0] == BINGO_SIZE) {
        return 1; // Bingo found
    }

    return 0; // No Bingo
}

void draw_number(int *drawn_number) {
    *drawn_number = rand() % 75 + 1; // Generate random number between 1 and 75
}

int main() {
    srand(time(NULL));
    
    BingoCard card;
    initialize_card(&card);
    print_card(&card);
    
    int drawn_number;
    while (1) {
        draw_number(&drawn_number);
        printf("\nDrawn Number: %d\n", drawn_number);
        mark_number(&card, drawn_number);
        print_card(&card);
        
        if (check_bingo(&card)) {
            printf("Bingo! You've won!\n");
            break;
        }
        
        char choice;
        printf("Continue drawing? (y/n): ");
        scanf(" %c", &choice);
        if (choice != 'y') {
            break;
        }
    }
    return 0;
}