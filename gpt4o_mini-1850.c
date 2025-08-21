//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

typedef struct {
    int numbers[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeCard(BingoCard *card) {
    int num_counts[MAX_NUMBER + 1] = {0};
    srand(time(NULL));

    for (int j = 0; j < BINGO_SIZE; j++) {
        for (int i = 0; i < BINGO_SIZE; i++) {
            int number;
            do {
                number = (rand() % MAX_NUMBER) + 1;
            } while (num_counts[number] >= 1);

            num_counts[number]++;
            card->numbers[i][j] = number;
            card->marked[i][j] = 0; // Unmarked by default
        }
    }

    card->marked[2][2] = 1; // Free space in the center
}

void printCard(BingoCard *card) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[i][j]) {
                printf("[%2d] ", card->numbers[i][j]);
            } else {
                printf(" %2d  ", card->numbers[i][j]);
            }
        }
        printf("\n");
    }
}

int checkBingo(BingoCard *card) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card->marked[i][0] && card->marked[i][1] && card->marked[i][2] &&
            card->marked[i][3] && card->marked[i][4]) {
            return 1; // Bingo! on rows
        }
        if (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] &&
            card->marked[3][i] && card->marked[4][i]) {
            return 1; // Bingo! on columns
        }
    }
    // Check diagonals
    if (card->marked[0][0] && card->marked[1][1] && card->marked[2][2] &&
        card->marked[3][3] && card->marked[4][4]) {
        return 1; // Bingo! on diagonal
    }
    if (card->marked[4][0] && card->marked[3][1] && card->marked[2][2] &&
        card->marked[1][3] && card->marked[0][4]) {
        return 1; // Bingo! on anti-diagonal
    }
    return 0; // No Bingo
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
                printf("Marked number: %d\n", number);
                return;
            }
        }
    }
    printf("Number %d not found on card.\n", number);
}

int main() {
    BingoCard card;
    initializeCard(&card);
    
    printf("Welcome to Bingo!\n");
    printCard(&card);
    
    int number, bingo = 0;
    while (!bingo) {
        printf("\nEnter a number called (1-75) or 0 to exit: ");
        scanf("%d", &number);
        
        if (number == 0) {
            printf("Exiting the game.\n");
            break;
        }

        if (number < 1 || number > MAX_NUMBER) {
            printf("Please enter a valid number between 1 and 75.\n");
            continue;
        }

        markNumber(&card, number);
        printCard(&card);
        bingo = checkBingo(&card);
        
        if (bingo) {
            printf("Bingo! You have won!\n");
        }
    }

    return 0;
}