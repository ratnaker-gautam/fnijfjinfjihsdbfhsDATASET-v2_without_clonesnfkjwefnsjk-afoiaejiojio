//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define TOTAL_NUMBERS 75

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE], int number);
bool checkWin(bool marked[BINGO_SIZE][BINGO_SIZE]);
void playBingo(int card[BINGO_SIZE][BINGO_SIZE]);

int main() {
    int bingoCard[BINGO_SIZE][BINGO_SIZE];
    playBingo(bingoCard);
    return 0;
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[TOTAL_NUMBERS+1] = {0};
    for (int j = 0; j < BINGO_SIZE; j++) {
        int colStart = j * 15 + 1;
        int colEnd = colStart + 14;
        for (int i = 0; i < BINGO_SIZE; i++) {
            int num;
            do {
                num = rand() % (colEnd - colStart + 1) + colStart;
            } while (numbers[num]);
            numbers[num] = 1;
            card[i][j] = num;
        }
    }
    card[2][2] = 0; // Free space in the center for traditional Bingo.
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE]) {
    printf("\n B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (marked[i][j]) {
                printf(" *%2d* ", card[i][j]);
            } else {
                if (card[i][j] == 0) {
                    printf("  *  ");
                } else {
                    printf("  %2d  ", card[i][j]);
                }
            }
        }
        printf("\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                marked[i][j] = true;
                return;
            }
        }
    }
}

bool checkWin(bool marked[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (marked[i][0] && marked[i][1] && marked[i][2] &&
            marked[i][3] && marked[i][4]) {
            return true; // Check rows
        }
    }
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (marked[0][i] && marked[1][i] && marked[2][i] &&
            marked[3][i] && marked[4][i]) {
            return true; // Check columns
        }
    }
    if (marked[0][0] && marked[1][1] && marked[2][2] &&
        marked[3][3] && marked[4][4]) {
        return true; // Check diagonal
    }
    if (marked[0][4] && marked[1][3] && marked[2][2] &&
        marked[3][1] && marked[4][0]) {
        return true; // Check reverse diagonal
    }
    return false; // No win detected
}

void playBingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    srand(time(NULL));
    bool marked[BINGO_SIZE][BINGO_SIZE] = {false};
    initializeCard(card);

    int number, calledNumbers[TOTAL_NUMBERS] = {0};
    int callsMade = 0;

    while (1) {
        printCard(card, marked);
        printf("Press Enter to call the next number...");
        getchar();

        do {
            number = rand() % TOTAL_NUMBERS + 1;
        } while (calledNumbers[number - 1]);

        calledNumbers[number - 1] = 1;
        callsMade++;
        printf("Called Number: %d\n", number);
        markNumber(card, marked, number);

        if (checkWin(marked)) {
            printCard(card, marked);
            printf("Bingo! You've won in %d calls!\n", callsMade);
            break;
        }
    }
}