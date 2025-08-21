//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_PAIRS 10
#define BOARD_SIZE (MAX_PAIRS * 2)
#define EMPTY ' '

void initializeBoard(char board[BOARD_SIZE]);
void shuffleBoard(char board[BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE]);
bool makeMove(char board[BOARD_SIZE], int firstChoice, int secondChoice, char* firstChar, char* secondChar);
void playGame(char board[BOARD_SIZE]);
bool isGameOver(char board[BOARD_SIZE]);

int main() {
    char board[BOARD_SIZE];
    initializeBoard(board);
    shuffleBoard(board);
    playGame(board);
    return 0;
}

void initializeBoard(char board[BOARD_SIZE]) {
    for (int i = 0; i < MAX_PAIRS; ++i) {
        board[i * 2] = 'A' + i;
        board[i * 2 + 1] = 'A' + i;
    }

    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i] = EMPTY;
    }
}

void shuffleBoard(char board[BOARD_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        int j = rand() % BOARD_SIZE;
        char temp = board[i];
        board[i] = board[j];
        board[j] = temp;
    }
}

void printBoard(char board[BOARD_SIZE]) {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; ++i) {
        if (board[i] == EMPTY) {
            printf("[ ] ");
        } else {
            printf("[%c] ", board[i]);
        }
        if ((i + 1) % 4 == 0) printf("\n");
    }
    printf("\n");
}

bool makeMove(char board[BOARD_SIZE], int firstChoice, int secondChoice, char* firstChar, char* secondChar) {
    if (board[firstChoice] != EMPTY && board[secondChoice] != EMPTY) {
        *firstChar = board[firstChoice];
        *secondChar = board[secondChoice];
        
        if (board[firstChoice] == board[secondChoice]) {
            board[firstChoice] = EMPTY;
            board[secondChoice] = EMPTY;
            return true;
        }
    }
    return false;
}

void playGame(char board[BOARD_SIZE]) {
    while (!isGameOver(board)) {
        printBoard(board);
        int firstChoice, secondChoice;
        printf("Select first position (0-%d): ", BOARD_SIZE - 1);
        scanf("%d", &firstChoice);
        printf("Select second position (0-%d): ", BOARD_SIZE - 1);
        scanf("%d", &secondChoice);

        char firstChar, secondChar;
        if (makeMove(board, firstChoice, secondChoice, &firstChar, &secondChar)) {
            printf("Matched! You found a pair: [%c] and [%c]\n", firstChar, secondChar);
        } else {
            printf("No match. Try again.\n");
        }
    }
    printf("Congratulations! You've matched all pairs!\n");
}

bool isGameOver(char board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        if (board[i] != EMPTY) {
            return false;
        }
    }
    return true;
}