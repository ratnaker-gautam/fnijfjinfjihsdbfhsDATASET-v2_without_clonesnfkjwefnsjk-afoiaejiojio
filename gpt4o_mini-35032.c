//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]);
void printCard(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE]);
void markNumber(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE], int number);
bool checkWin(bool marked[BINGO_SIZE][BINGO_SIZE]);
void drawNumber(int *drawnNumbers, int *count);
void playBingo();

int main() {
    srand(time(0));
    playBingo();
    return 0;
}

void playBingo() {
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE] = {false};
    int drawnNumbers[MAX_NUM];
    int count = 0;
    char choice;

    initializeCard(card);

    printf("Your Bingo Card:\n");
    printCard(card, marked);

    while (true) {
        printf("Press 'd' to draw a number or 'q' to quit: ");
        scanf(" %c", &choice);
        
        if (choice == 'q') {
            printf("Thanks for playing!\n");
            break;
        } else if (choice == 'd') {
            drawNumber(drawnNumbers, &count);
            printf("Numbers drawn so far:\n");
            for (int i = 0; i < count; i++) {
                printf("%d ", drawnNumbers[i]);
            }
            printf("\n");
            markNumber(card, marked, drawnNumbers[count - 1]);

            printf("Your Bingo Card:\n");
            printCard(card, marked);
            if (checkWin(marked)) {
                printf("BINGO! You've won!\n");
                break;
            }
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
}

void initializeCard(int card[BINGO_SIZE][BINGO_SIZE]) {
    int num;
    for (int col = 0; col < BINGO_SIZE; col++) {
        int min = col * 15 + 1;
        int max = min + 15;
        int nums[15] = {0};

        for (int i = 0; i < 5; i++) {
            do {
                num = (rand() % (max - min)) + min;
            } while (nums[num - min] != 0);
            nums[num - min] = 1;
            card[i][col] = num;
        }
    }
    card[2][2] = 0; // Free space
}

void printCard(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (marked[row][col]) {
                printf("[%2d] ", card[row][col]); // Marked number
            } else {
                printf(" %2d  ", card[row][col]); // Unmarked number
            }
        }
        printf("\n");
    }
}

void markNumber(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                marked[row][col] = true;
                return;
            }
        }
    }
}

bool checkWin(bool marked[BINGO_SIZE][BINGO_SIZE]) {
    for (int row = 0; row < BINGO_SIZE; row++) { // Check rows
        bool win = true;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (!marked[row][col]) {
                win = false;
                break;
            }
        }
        if (win) return true;
    }

    for (int col = 0; col < BINGO_SIZE; col++) { // Check columns
        bool win = true;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (!marked[row][col]) {
                win = false;
                break;
            }
        }
        if (win) return true;
    }
    
    // Check diagonals
    bool win = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!marked[i][i]) {
            win = false;
            break;
        }
    }
    if (win) return true;

    win = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (!marked[i][BINGO_SIZE - 1 - i]) {
            win = false;
            break;
        }
    }
    return win;
}

void drawNumber(int *drawnNumbers, int *count) {
    int number;
    bool exists;

    do {
        exists = false;
        number = rand() % MAX_NUM + 1;
        for (int i = 0; i < *count; i++) {
            if (drawnNumbers[i] == number) {
                exists = true;
                break;
            }
        }
    } while (exists);
    
    drawnNumbers[*count] = number;
    (*count)++;
}