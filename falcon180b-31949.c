//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int playerScore = 0;
    int computerScore = 0;
    int playerLives = 5;
    int computerLives = 5;

    char playerName[20] = "Player";
    char computerName[20] = "Computer";

    char board[10][20];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 20; j++) {
            board[i][j] = '-';
        }
    }

    char playerSymbol = 'X';
    char computerSymbol = 'O';

    int playerRow = 0;
    int computerRow = 9;

    while (playerLives > 0 && computerLives > 0) {
        system("clear");
        printf("Player Score: %d\n", playerScore);
        printf("Computer Score: %d\n", computerScore);
        printf("\n");

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 20; j++) {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        printf("\n");
        printf("Player's turn\n");
        printf("Press a key to place your symbol...\n");
        char playerInput;
        scanf(" %c", &playerInput);
        int playerColumn = playerInput - '0';

        if (playerRow >= 0 && playerRow < 10 && playerColumn >= 0 && playerColumn < 20 && board[playerRow][playerColumn] == '-') {
            board[playerRow][playerColumn] = playerSymbol;
            playerScore++;
            playerRow++;
        } else {
            printf("Invalid move. Try again.\n");
        }

        if (playerRow == 10) {
            printf("\n");
            printf("Player wins!\n");
            break;
        }

        int computerColumn = rand() % 10;
        while (computerColumn >= 0 && computerColumn < 20 && board[computerRow][computerColumn]!= '-') {
            computerColumn = rand() % 10;
        }

        board[computerRow][computerColumn] = computerSymbol;
        computerScore++;

        if (computerRow == 0) {
            printf("\n");
            printf("Computer wins!\n");
            break;
        }

        system("sleep 1");
    }

    if (playerScore > computerScore) {
        printf("\n");
        printf("Player wins!\n");
    } else if (computerScore > playerScore) {
        printf("\n");
        printf("Computer wins!\n");
    } else {
        printf("\n");
        printf("Tie game!\n");
    }

    return 0;
}