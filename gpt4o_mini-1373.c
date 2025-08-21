//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 75
#define BINGO_SIZE 5

typedef struct {
    int grid[BINGO_SIZE][BINGO_SIZE];
    int marked[BINGO_SIZE][BINGO_SIZE];
} BingoCard;

void initializeBingoCard(BingoCard *card);
void printBingoCard(BingoCard *card);
void markNumber(BingoCard *card, int number);
int checkBingo(BingoCard *card);
void generateBingoNumbers(int numbers[], int size);
void displayBingoNumbers(int numbers[], int size);

int main() {
    srand(time(NULL));
    BingoCard playerCard;
    int bingoNumbers[MAX_NUMBERS];
    int numbersDrawn[BINGO_SIZE * BINGO_SIZE] = {0};
    int totalDrawn = 0, number;

    initializeBingoCard(&playerCard);
    generateBingoNumbers(bingoNumbers, MAX_NUMBERS);

    printf("Welcome to the Bingo Simulator!\n");
    printf("Your Bingo Card:\n");
    printBingoCard(&playerCard);

    while (totalDrawn < MAX_NUMBERS) {
        number = bingoNumbers[totalDrawn];

        printf("Number drawn: %d\n", number);
        markNumber(&playerCard, number);
        totalDrawn++;

        if (checkBingo(&playerCard)) {
            printf("Bingo! You've won!\n");
            break;
        }

        printf("Your Bingo Card after marking:\n");
        printBingoCard(&playerCard);
    }

    if (totalDrawn == MAX_NUMBERS) {
        printf("No Bingo after 75 numbers drawn. Better luck next time!\n");
    }

    return 0;
}

void initializeBingoCard(BingoCard *card) {
    int i, j, n;
    int seen[16] = {0};

    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            do {
                n = (rand() % 15) + (i * 15) + 1; // 1-15 for specific columns
            } while (seen[n]);
            seen[n] = 1; 
            card->grid[i][j] = n;
            card->marked[i][j] = 0; // Unmarked
        }
    }
    card->grid[2][2] = 0; // Free space
    card->marked[2][2] = 1; 
}

void printBingoCard(BingoCard *card) {
    const char *header = " B   I   N   G   O  \n";
    printf("%s", header);
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->marked[i][j])
                printf("[X] ");
            else if (card->grid[i][j] == 0)
                printf("     "); // Free space
            else
                printf("[%2d] ", card->grid[i][j]);
        }
        printf("\n");
    }
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card->grid[i][j] == number) {
                card->marked[i][j] = 1; // Mark as called
            }
        }
    }
}

int checkBingo(BingoCard *card) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        // Check rows and columns
        if ((card->marked[i][0] && card->marked[i][1] && card->marked[i][2] && card->marked[i][3] && card->marked[i][4]) ||
            (card->marked[0][i] && card->marked[1][i] && card->marked[2][i] && card->marked[3][i] && card->marked[4][i])) {
            return 1; // Bingo found
        }
    }

    // Check diagonals
    if ((card->marked[0][0] && card->marked[1][1] && card->marked[2][2] && card->marked[3][3] && card->marked[4][4]) ||
        (card->marked[0][4] && card->marked[1][3] && card->marked[2][2] && card->marked[3][1] && card->marked[4][0])) {
        return 1; // Bingo found
    }

    return 0; // No Bingo
}

void generateBingoNumbers(int numbers[], int size) {
    for (int i = 0; i < size; i++) {
        numbers[i] = i + 1;
    }

    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
}