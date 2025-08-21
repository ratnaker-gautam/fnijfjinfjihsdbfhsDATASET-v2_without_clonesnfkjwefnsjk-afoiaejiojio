//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4 // The dimensions of the game
#define TOTAL_CARDS (SIZE * SIZE)

char cards[TOTAL_CARDS];
char display[TOTAL_CARDS];
int playerScores[2] = {0, 0};
int currentPlayer = 0;

void setupCards() {
    char symbols[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    for (int i = 0; i < TOTAL_CARDS / 2; i++) {
        cards[i] = symbols[i];
        cards[i + TOTAL_CARDS / 2] = symbols[i];
    }

    // Shuffle cards
    for (int i = 0; i < TOTAL_CARDS; i++) {
        int j = rand() % TOTAL_CARDS;
        char temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }

    for (int i = 0; i < TOTAL_CARDS; i++) {
        display[i] = '*'; // hidden cards
    }
}

void printBoard() {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", display[i * SIZE + j]);
        }
        printf("\n");
    }
}

bool makeMove(int first, int second) {
    if (cards[first] == cards[second]) {
        printf("Player %d found a match: %c\n", currentPlayer + 1, cards[first]);
        display[first] = cards[first];
        display[second] = cards[second];
        playerScores[currentPlayer]++;
        return true;
    } else {
        printf("Player %d did not find a match\n", currentPlayer + 1);
        return false;
    }
}

bool isGameComplete() {
    for (int i = 0; i < TOTAL_CARDS; i++) {
        if (display[i] == '*') {
            return false;
        }
    }
    return true;
}

void switchPlayer() {
    currentPlayer = (currentPlayer + 1) % 2;
}

int main() {
    srand(time(NULL));
    setupCards();
    
    while (!isGameComplete()) {
        printBoard();
        printf("Player %d's turn.\n", currentPlayer + 1);
        
        int firstCard, secondCard;
        printf("Enter the first card (1-%d): ", TOTAL_CARDS);
        scanf("%d", &firstCard);
        firstCard--; // adjust for zero indexing
        
        printf("Enter the second card (1-%d): ", TOTAL_CARDS);
        scanf("%d", &secondCard);
        secondCard--; // adjust for zero indexing
        
        if (firstCard < 0 || firstCard >= TOTAL_CARDS || secondCard < 0 || secondCard >= TOTAL_CARDS || firstCard == secondCard) {
            printf("Invalid input. Try again.\n");
            continue;
        }
        
        if (display[firstCard] != '*' || display[secondCard] != '*') {
            printf("One or both cards are already revealed. Try different ones.\n");
            continue;
        }
        
        display[firstCard] = cards[firstCard];
        display[secondCard] = cards[secondCard];
        
        if (!makeMove(firstCard, secondCard)) {
            switchPlayer();
            // Hide unmatched cards
            display[firstCard] = '*';
            display[secondCard] = '*';
        }
        
        if (isGameComplete()) {
            printBoard();
            printf("Game Over! Scores:\nPlayer 1: %d\nPlayer 2: %d\n", playerScores[0], playerScores[1]);
            if (playerScores[0] > playerScores[1]) {
                printf("Player 1 wins!\n");
            } else if (playerScores[1] > playerScores[0]) {
                printf("Player 2 wins!\n");
            } else {
                printf("It's a tie!\n");
            }
        }
    }

    return 0;
}