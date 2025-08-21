//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initialize_card(BingoCard *card) {
    int numbers[MAX_NUMBER] = {0};
    int num;

    srand(time(NULL));

    // Generate numbers for Bingo card
    for (int c = 0; c < BINGO_SIZE; c++) {
        int col_min = c * 15 + 1;
        int col_max = (c + 1) * 15;

        for (int r = 0; r < BINGO_SIZE; r++) {
            do {
                num = (rand() % (col_max - col_min + 1)) + col_min;
            } while (numbers[num - 1] != 0);
            
            card->card[r][c] = num;
            numbers[num - 1] = 1; // Mark this number as used
        }
    }

    // Set the free space in the center
    card->marked[2][2] = true;
    card->card[2][2] = 0; // Mark the free spot as 0

    // Initialize the marked array
    for (int r = 0; r < BINGO_SIZE; r++) {
        for (int c = 0; c < BINGO_SIZE; c++) {
            card->marked[r][c] = false;
        }
    }
    card->marked[2][2] = true; // The center is always marked
}

void print_card(BingoCard *card) {
    printf(" B   I   N   G   O\n");
    for (int r = 0; r < BINGO_SIZE; r++) {
        for (int c = 0; c < BINGO_SIZE; c++) {
            if (card->marked[r][c]) {
                printf(" *  ");
            } else {
                printf("%2d  ", card->card[r][c]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

int draw_number() {
    return rand() % MAX_NUMBER + 1;
}

bool mark_number(BingoCard *card, int number) {
    for (int r = 0; r < BINGO_SIZE; r++) {
        for (int c = 0; c < BINGO_SIZE; c++) {
            if (card->card[r][c] == number) {
                card->marked[r][c] = true;
                return true;
            }
        }
    }
    return false;
}

bool check_bingo(BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card->marked[i][0] && card->marked[i][1] && card->marked[i][2] && card->marked[i][3] && card->marked[i][4]) || 
            (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] && card->marked[3][i] && card->marked[4][i])) {
            return true;
        }
    }

    // Check diagonals
    if ((card->marked[0][0] && card->marked[1][1] && card->marked[2][2] && card->marked[3][3] && card->marked[4][4]) ||
        (card->marked[0][4] && card->marked[1][3] && card->marked[2][2] && card->marked[3][1] && card->marked[4][0])) {
        return true;
    }

    return false;
}

int main() {
    BingoCard playerCard;
    bool is_bingo = false;
    int drawn_number;

    initialize_card(&playerCard);
    
    printf("Your Bingo Card:\n");
    print_card(&playerCard);

    while (!is_bingo) {
        drawn_number = draw_number();
        printf("Drawn Number: %d\n", drawn_number);
        
        if (mark_number(&playerCard, drawn_number)) {
            printf("Marked Number %d on your card.\n", drawn_number);
        } else {
            printf("Number %d not found on your card.\n", drawn_number);
        }

        print_card(&playerCard);
        is_bingo = check_bingo(&playerCard);

        if (is_bingo) {
            printf("BINGO! You've won!\n");
        }
        
        // Optional play with a delay
        // sleep(1); // Uncomment to add a delay between draws
    }

    return 0;
}