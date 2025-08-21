//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5 // size of the bingo card
#define NUMBERS 75 // total number of bingo numbers

void generateBingoCard(int card[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            card[i][j] = rand() % NUMBERS + 1; // generate a random number between 1 and 75
        }
    }
}

void printBingoCard(int card[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void playBingo(int card[SIZE][SIZE], int numbers[NUMBERS]) {
    int i, j, win = 0;
    for (i = 0; i < NUMBERS; i++) {
        int num = numbers[i];
        for (j = 0; j < SIZE; j++) {
            if (card[j][num % SIZE] == num) {
                win = 1;
                break;
            }
        }
        if (win) {
            break;
        }
    }
    if (win) {
        printf("Bingo! You win!\n");
    } else {
        printf("Sorry, you didn't win this time.\n");
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator with the current time

    int numbers[NUMBERS]; // array to store the bingo numbers
    int card[SIZE][SIZE]; // array to store the bingo card

    generateBingoCard(card); // generate a random bingo card

    int i;
    for (i = 0; i < NUMBERS; i++) {
        numbers[i] = rand() % NUMBERS + 1; // generate a random bingo number
    }

    printf("Your bingo card:\n");
    printBingoCard(card);

    printf("\nBingo numbers:\n");
    for (i = 0; i < NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }

    playBingo(card, numbers);

    return 0;
}