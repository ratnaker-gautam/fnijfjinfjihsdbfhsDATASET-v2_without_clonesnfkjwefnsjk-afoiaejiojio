//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: rigorous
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

void generate_bingo_card(BingoCard *card) {
    int numbers[BINGO_SIZE][15] = {0};

    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < 15; j++) {
            numbers[i][j] = (i * 15) + j + 1;
        }
        
        // Randomly select 5 numbers from the range for each column
        for (int j = 0; j < BINGO_SIZE; j++) {
            int idx = rand() % (15 - j);  
            card->card[j][i] = numbers[i][idx];
            numbers[i][idx] = numbers[i][14 - j]; // Ensure it's not selected again
        }
    }
    card->marked[2][2] = true; // Free space in the center
}

void print_bingo_card(BingoCard card) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card.marked[i][j]) {
                printf(" *  ");
            } else {
                printf("%2d  ", card.card[i][j]);
            }
        }
        printf("\n");
    }
}

bool check_bingo(BingoCard card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        // Check rows and columns
        if ((card.marked[i][0] && card.marked[i][1] && card.marked[i][2] && card.marked[i][3] && card.marked[i][4]) || 
            (card.marked[0][i] && card.marked[1][i] && card.marked[2][i] && card.marked[3][i] && card.marked[4][i])) {
            return true;
        }
    }
    // Check diagonals
    if ((card.marked[0][0] && card.marked[1][1] && card.marked[2][2] && card.marked[3][3] && card.marked[4][4]) || 
        (card.marked[0][4] && card.marked[1][3] && card.marked[2][2] && card.marked[3][1] && card.marked[4][0])) {
        return true;
    }
    return false;
}

void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->card[i][j] == number) {
                card->marked[i][j] = true;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    BingoCard playerCard;
    generate_bingo_card(&playerCard);
    print_bingo_card(playerCard);
    
    int drawnNumbers[MAX_NUMBER] = {0};
    int drawCount = 0;

    printf("Press ENTER to start drawing numbers. Type 'quit' to exit.\n");
    char input[10];
    
    while (1) {
        printf("Draw a number (between 1 and 75): ");
        fgets(input, sizeof(input), stdin);
        if (input[0] == '\n') {
            int number = rand() % MAX_NUMBER + 1;

            if (drawnNumbers[number - 1] == 0) {
                drawnNumbers[number - 1] = 1;
                drawCount++;
                printf("Drawn number: %d\n", number);
                mark_number(&playerCard, number);
                print_bingo_card(playerCard);

                if (check_bingo(playerCard)) {
                    printf("Bingo! You've won!\n");
                    break;
                }
            } else {
                printf("Number %d has already been drawn. Try again.\n", number);
            }
        } else if (strncmp(input, "quit", 4) == 0) {
            break;
        }
    }

    printf("Game Over. You drew a total of %d numbers.\n", drawCount);
    return 0;
}