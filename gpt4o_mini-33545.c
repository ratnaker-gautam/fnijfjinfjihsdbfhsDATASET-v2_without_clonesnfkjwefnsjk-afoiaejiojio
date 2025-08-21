//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define NUM_COUNT 75

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE];
    bool won;
} BingoCard;

void initialize_bingo_card(BingoCard *card) {
    int num, count = 0;
    bool inCard[NUM_COUNT + 1] = {false};

    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            do {
                num = (col * 15) + (rand() % 15) + 1; // Numbers range from 1 to 75
            } while (inCard[num]);

            card->numbers[row][col] = num;
            inCard[num] = true;
            
            // Mark center square as free
            if (row == 2 && col == 2) {
                card->marked[row][col] = true;
                card->numbers[row][col] = 0; // free space
            } else {
                card->marked[row][col] = false;
            }
            count++;
        }
    }
    card->won = false;
}

void print_bingo_card(BingoCard *card) {
    printf("B    I    N    G    O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->marked[row][col]) {
                printf("[*]  ");
            } else if (card->numbers[row][col] == 0) {
                printf("[ ]  "); // Free space
            } else {
                printf("[%2d] ", card->numbers[row][col]);
            }
        }
        printf("\n");
    }
}

void mark_number(BingoCard *card, int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card->numbers[row][col] == number) {
                card->marked[row][col] = true;
            }
        }
    }
}

bool check_bingo(BingoCard *card) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card->marked[i][0] && card->marked[i][1] && 
             card->marked[i][2] && card->marked[i][3] && card->marked[i][4]) || 
            (card->marked[0][i] && card->marked[1][i] && 
             card->marked[2][i] && card->marked[3][i] && card->marked[4][i])) {
            return true;
        }
    }
    // Check diagonals
    if ((card->marked[0][0] && card->marked[1][1] && 
         card->marked[2][2] && card->marked[3][3] && card->marked[4][4]) || 
        (card->marked[0][4] && card->marked[1][3] && 
         card->marked[2][2] && card->marked[3][1] && card->marked[4][0])) {
        return true;
    }
    return false;
}

void play_bingo(BingoCard *card) {
    int drawn_numbers[NUM_COUNT] = {0};
    int num_drawn, bingo_idx = 0;

    while (bingo_idx < NUM_COUNT) {
        num_drawn = rand() % 75 + 1;
        if (drawn_numbers[num_drawn - 1] == 0) {
            printf("Number drawn: %d\n", num_drawn);
            mark_number(card, num_drawn);
            if (check_bingo(card)) {
                card->won = true;
                printf("BINGO!\n");
                break;
            }
            drawn_numbers[num_drawn - 1] = 1; // Mark as drawn
            print_bingo_card(card);
            bingo_idx++;
            sleep(1);
        }
    }
}

int main() {
    srand(time(NULL));
    
    BingoCard card;
    initialize_bingo_card(&card);
    print_bingo_card(&card);
    
    printf("\n--- Starting Bingo Game! ---\n");
    play_bingo(&card);
    
    if (!card.won) {
        printf("No Bingo this time, better luck next time!\n");
    }

    return 0;
}