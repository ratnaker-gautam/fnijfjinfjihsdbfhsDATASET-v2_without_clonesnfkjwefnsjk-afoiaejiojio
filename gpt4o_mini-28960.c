//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_NUM 75

typedef struct {
    int card[SIZE][SIZE];
    int marked[SIZE][SIZE];
} BingoCard;

void initCard(BingoCard *card) {
    int numbers[MAX_NUM] = {0};
    int count = 0;

    // Randomly generate numbers for bingo card
    while (count < SIZE * SIZE) {
        int num = rand() % MAX_NUM + 1; // random number from 1 to 75
        if (numbers[num - 1] == 0) {
            numbers[num - 1] = 1; // mark number as used
            card->card[count / SIZE][count % SIZE] = num;
            card->marked[count / SIZE][count % SIZE] = 0; // not marked yet
            count++;
        }
    }
}

void printCard(BingoCard *card) {
    printf("B   I   N   G   O\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card->marked[i][j] == 1) {
                printf("[X] ");
            } else {
                printf("%2d  ", card->card[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

int checkWin(BingoCard *card) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        int win = 1;
        for (int j = 0; j < SIZE; j++) {
            if (card->marked[i][j] == 0) {
                win = 0;
                break;
            }
        }
        if (win) return 1;
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        int win = 1;
        for (int i = 0; i < SIZE; i++) {
            if (card->marked[i][j] == 0) {
                win = 0;
                break;
            }
        }
        if (win) return 1;
    }

    // Check diagonals
    int win = 1;
    for (int i = 0; i < SIZE; i++) {
        if (card->marked[i][i] == 0) {
            win = 0;
            break;
        }
    }
    if (win) return 1;

    win = 1;
    for (int i = 0; i < SIZE; i++) {
        if (card->marked[i][SIZE - 1 - i] == 0) {
            win = 0;
            break;
        }
    }

    return win;
}

void markNumber(BingoCard *card, int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card->card[i][j] == number) {
                card->marked[i][j] = 1; // Mark the number as found
            }
        }
    }
}

int main() {
    srand(time(NULL));
    BingoCard playerCard;
    initCard(&playerCard);
    int draw, isWin = 0;
    
    printf("Welcome to Bingo! The game begins. Drawing numbers...\n\n");
    
    while (!isWin) {
        draw = rand() % MAX_NUM + 1; // draw a number (1-75)
        printf("Number Drawn: %d\n", draw);
        
        markNumber(&playerCard, draw);
        printCard(&playerCard);
        
        isWin = checkWin(&playerCard);
        
        if (isWin) {
            printf("BINGO! You've won!\n");
            break;
        }

        // Wait for the user to press enter
        printf("Press Enter to continue to next draw...");
        getchar();
        printf("\n");
    }

    return 0;
}