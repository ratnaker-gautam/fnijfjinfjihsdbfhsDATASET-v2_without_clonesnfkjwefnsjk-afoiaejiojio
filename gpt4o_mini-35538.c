//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 5

void generateCard(int card[SIZE][SIZE]) {
    int numbers[75] = {0};
    for (int i = 0; i < 75; i++) {
        numbers[i] = i + 1;
    }

    // Shuffle the numbers array
    for (int i = 0; i < 75; i++) {
        int j = rand() % 75;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Fill the BINGO card
    int index = 0;
    for (int col = 0; col < SIZE; col++) {
        int start = col * 15 + 1;
        int end = start + 14;
        for (int row = 0; row < SIZE; row++) {
            if (col == 2 && row == 2) {
                card[row][col] = 0; // Free space
            } else {
                while (true) {
                    int num = numbers[index++];
                    if (num >= start && num <= end) {
                        card[row][col] = num;
                        break;
                    }
                }
            }
        }
    }
}

void printCard(int card[SIZE][SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

void markNumber(int card[SIZE][SIZE], int number) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark the number as 0
            }
        }
    }
}

bool checkWin(int card[SIZE][SIZE]) {
    // Check rows
    for (int row = 0; row < SIZE; row++) {
        bool win = true;
        for (int col = 0; col < SIZE; col++) {
            if (card[row][col] != 0) {
                win = false;
                break;
            }
        }
        if (win) return true;
    }

    // Check columns
    for (int col = 0; col < SIZE; col++) {
        bool win = true;
        for (int row = 0; row < SIZE; row++) {
            if (card[row][col] != 0) {
                win = false;
                break;
            }
        }
        if (win) return true;
    }

    // Check diagonals
    bool win = true;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][i] != 0) {
            win = false;
            break;
        }
    }
    if (win) return true;

    win = true;
    for (int i = 0; i < SIZE; i++) {
        if (card[i][SIZE - i - 1] != 0) {
            win = false;
            break;
        }
    }
    return win;
}

int main() {
    srand(time(NULL));
    int card[SIZE][SIZE];
    generateCard(card);
    
    printf("Your Bingo Card:\n");
    printCard(card);

    while (true) {
        printf("\nEnter a number called (1-75), or 0 to exit: ");
        int calledNumber;
        scanf("%d", &calledNumber);

        if (calledNumber == 0) {
            printf("Exiting the game. Bye!\n");
            break;
        } else if (calledNumber < 1 || calledNumber > 75) {
            printf("Invalid number. Please enter a number between 1 and 75.\n");
            continue;
        }

        markNumber(card, calledNumber);
        printf("\nUpdated Bingo Card:\n");
        printCard(card);

        if (checkWin(card)) {
            printf("BINGO! You've won!\n");
            break;
        }
    }

    return 0;
}