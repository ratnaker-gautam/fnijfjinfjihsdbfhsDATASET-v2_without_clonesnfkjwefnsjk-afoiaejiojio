//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

typedef struct {
    int board[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initialize_card(BingoCard *card) {
    int numbers_added[MAX_NUM + 1] = {0};  // Track numbers already added to the card
    srand(time(NULL));

    for (int col = 0; col < BINGO_SIZE; col++) {
        int numbers_to_add = (col == 0) ? 5 : 4;  // Column 1 gets 5 numbers, others get 4
        int min = col * 15 + 1;
        int max = min + 14;

        for (int count = 0; count < numbers_to_add; count++) {
            int num;
            do {
                num = rand() % (max - min + 1) + min;
            } while (numbers_added[num]);

            numbers_added[num] = 1;  // Mark this number as added
            card->board[count][col] = num;
            card->marked[count][col] = 0;  // Initially, no numbers are marked
        }
    }
    card->board[2][2] = 0; // Free space in the center
    card->marked[2][2] = 1; // Mark center as free
}

void print_card(const BingoCard* card) {
    printf("   B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[i][j]) {
                printf("[*] ");
            } else if (card->board[i][j] == 0) {
                printf("[ ] "); // Free space
            } else {
                printf("[%2d] ", card->board[i][j]);
            }
        }
        printf("\n");
    }
}

int check_bingo(const BingoCard* card) {
    // Check rows and columns for bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        int row_bingo = 1;
        int col_bingo = 1;
        for (int j = 0; j < BINGO_SIZE; j++) {
            row_bingo &= card->marked[i][j];
            col_bingo &= card->marked[j][i];
        }
        if (row_bingo || col_bingo) {
            return 1; // Bingo found
        }
    }
    // Check diagonals
    int diag1_bingo = 1;
    int diag2_bingo = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        diag1_bingo &= card->marked[i][i];
        diag2_bingo &= card->marked[i][BINGO_SIZE - 1 - i];
    }
    return diag1_bingo || diag2_bingo;
}

void mark_number(BingoCard *card, int num) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->board[i][j] == num) {
                card->marked[i][j] = 1; // Mark the number
            }
        }
    }
}

int main() {
    BingoCard my_card;
    initialize_card(&my_card);

    int number_drawn;
    int rounds = 0;
    int bingo = 0;

    printf("Gather ye round, for the Bingo game doth begin!\n");
    printf("Your Bingo Card:\n");
    print_card(&my_card);

    while (!bingo) {
        printf("\nRound %d, draw a number between 1 and %d:\n", ++rounds, MAX_NUM);
        number_drawn = rand() % MAX_NUM + 1; // Simulating the drawing of numbers
        printf("Number drawn: %d\n", number_drawn);
        
        mark_number(&my_card, number_drawn);
        print_card(&my_card);
        
        bingo = check_bingo(&my_card);
        
        if (bingo) {
            printf("Hark! Thou hast won Bingo after %d rounds!\n", rounds);
            break;
        }
        // Simulate delay for the next draw
        printf("Wait a moment whilst we prepare for the next draw...\n");
        sleep(1);
    }

    printf("The Bingo game hath concluded. Mayhaps we shall play again!\n");
    return 0;
}