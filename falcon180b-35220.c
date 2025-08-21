//Falcon-180B DATASET v1.0 Category: Table Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int rollDice() {
    int dice1 = rand() % 6 + 1;
    int dice2 = rand() % 6 + 1;
    return dice1 + dice2;
}

void printBoard() {
    printf("\n");
    for (int i = 1; i <= 10; i++) {
        printf(" %d", i);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int player1Score = 0;
    int player2Score = 0;
    int turn = 1;
    int choice;
    int roll;
    int start = 1;
    int end = 10;
    int current = start;

    while (player1Score!= 100 && player2Score!= 100) {
        printf("\nPlayer 1's turn\n");
        choice = rollDice();
        roll = rollDice();
        if (choice == 1) {
            current += roll;
        } else if (choice == 2) {
            current -= roll;
        } else if (choice == 3) {
            current += roll;
        } else if (choice == 4) {
            current -= roll;
        } else if (choice == 5) {
            current += roll;
        } else {
            current -= roll;
        }
        if (current >= end) {
            player1Score += 10;
            current = start;
        } else if (current <= start) {
            player2Score += 10;
            current = end;
        }
        printBoard();
        printf("\nPlayer 1's score: %d\n", player1Score);
        printf("Player 2's score: %d\n", player2Score);
        turn++;
    }

    if (player1Score == 100) {
        printf("\nPlayer 1 wins!\n");
    } else {
        printf("\nPlayer 2 wins!\n");
    }

    return 0;
}