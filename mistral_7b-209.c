//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define Bingo Card structure
typedef struct {
    int numbers[5][5];
    int isBingo;
} BingoCard;

// Function to print Bingo Card
void printCard(BingoCard card) {
    printf("\n");
    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 5; j++) {
            printf("%d ", card.numbers[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if Bingo
int checkBingo(BingoCard card) {
    int row, col, diag1, diag2;
    for(row = 0; row < 5; row++) {
        for(col = 0; col < 5; col++) {
            if(card.numbers[row][col] > 0) {
                if(col == 0 && row != 4) {
                    // Check columns
                    for(int c = 0; c < 5; c++) {
                        if(card.numbers[row][c] != card.numbers[row][col]) {
                            return 0;
                        }
                    }
                }
                if(row == 0 && col != 4) {
                    // Check rows
                    for(int r = 0; r < 5; r++) {
                        if(card.numbers[r][col] != card.numbers[row][col]) {
                            return 0;
                        }
                    }
                }
                if(row == col) {
                    diag1++;
                }
                if(row + col == 4) {
                    diag2++;
                }
            }
        }
    }
    return (diag1 == 5 || diag2 == 5);
}

// Function to generate random number
int generateNumber() {
    return rand() % 76 + 1;
}

// Function to call Bingo
void callBingo(BingoCard *card) {
    int number = generateNumber();
    printf("\nNumber called: %d\n", number);
    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 5; j++) {
            if(card->numbers[i][j] == number) {
                card->numbers[i][j] = 0;
                if(checkBingo(*card)) {
                    printf("BINGO! You win!\n");
                    printCard(*card);
                    exit(0);
                }
            }
        }
    }
}

int main() {
    // Initialize Random Seed
    srand(time(NULL));

    // Create a Bingo Card
    BingoCard myCard;
    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 5; j++) {
            myCard.numbers[i][j] = rand() % 76 + 1;
        }
    }

    // Print Initial Bingo Card
    printCard(myCard);

    // Start Bingo Game
    printf("\n--- Let's Start the Game ---\n");
    while(1) {
        callBingo(&myCard);
    }

    return 0;
}