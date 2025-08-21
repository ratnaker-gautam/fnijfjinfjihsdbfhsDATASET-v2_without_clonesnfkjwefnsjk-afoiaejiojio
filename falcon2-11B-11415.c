//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ROWS 5
#define COLS 5
#define DIAG1 10
#define DIAG2 15
#define NUM_GAMES 10

int main() {
    int gameCount = 0;
    int playerChosen[ROWS][COLS];
    int playerResult[ROWS][COLS];
    int i, j, k;
    char input[100];

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            playerChosen[i][j] = 0;
            playerResult[i][j] = 0;
        }
    }

    while (gameCount < NUM_GAMES) {
        printf("Game %d:\n", gameCount + 1);
        printf("Enter 5 numbers in a 5x5 grid:\n");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("Row %d, Column %d: ", i + 1, j + 1);
                fgets(input, sizeof(input), stdin);
                sscanf(input, "%d", &playerChosen[i][j]);
            }
        }

        srand(time(NULL));

        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                playerResult[i][j] = rand() % 100;
            }
        }

        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (playerChosen[i][j] == playerResult[i][j]) {
                    playerResult[i][j] = 1;
                }
            }
        }

        printf("\nPlayer's numbers: ");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%d ", playerChosen[i][j]);
            }
        }
        printf("\n\n");

        printf("Computer's numbers: ");
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%d ", playerResult[i][j]);
            }
        }
        printf("\n\n");

        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (playerChosen[i][j] == playerResult[i][j]) {
                    playerResult[i][j] = 1;
                }
            }
        }

        printf("\nWinning combinations:\n");
        if (playerChosen[0][0] == playerResult[0][0] &&
            playerChosen[0][1] == playerResult[0][1] &&
            playerChosen[0][2] == playerResult[0][2] &&
            playerChosen[0][3] == playerResult[0][3] &&
            playerChosen[0][4] == playerResult[0][4]) {
            printf("Row 1 - %d\n", playerResult[0][0]);
        }
        if (playerChosen[1][0] == playerResult[1][0] &&
            playerChosen[1][1] == playerResult[1][1] &&
            playerChosen[1][2] == playerResult[1][2] &&
            playerChosen[1][3] == playerResult[1][3] &&
            playerChosen[1][4] == playerResult[1][4]) {
            printf("Row 2 - %d\n", playerResult[1][0]);
        }
        if (playerChosen[2][0] == playerResult[2][0] &&
            playerChosen[2][1] == playerResult[2][1] &&
            playerChosen[2][2] == playerResult[2][2] &&
            playerChosen[2][3] == playerResult[2][3] &&
            playerChosen[2][4] == playerResult[2][4]) {
            printf("Row 3 - %d\n", playerResult[2][0]);
        }
        if (playerChosen[3][0] == playerResult[3][0] &&
            playerChosen[3][1] == playerResult[3][1] &&
            playerChosen[3][2] == playerResult[3][2] &&
            playerChosen[3][3] == playerResult[3][3] &&
            playerChosen[3][4] == playerResult[3][4]) {
            printf("Row 4 - %d\n", playerResult[3][0]);
        }
        if (playerChosen[0][0] == playerResult[0][0] &&
            playerChosen[1][0] == playerResult[1][0] &&
            playerChosen[2][0] == playerResult[2][0] &&
            playerChosen[3][0] == playerResult[3][0] &&
            playerChosen[4][0] == playerResult[4][0]) {
            printf("Column 1 - %d\n", playerResult[0][0]);
        }
        if (playerChosen[0][1] == playerResult[0][1] &&
            playerChosen[1][1] == playerResult[1][1] &&
            playerChosen[2][1] == playerResult[2][1] &&
            playerChosen[3][1] == playerResult[3][1] &&
            playerChosen[4][1] == playerResult[4][1]) {
            printf("Column 2 - %d\n", playerResult[0][1]);
        }
        if (playerChosen[0][2] == playerResult[0][2] &&
            playerChosen[1][2] == playerResult[1][2] &&
            playerChosen[2][2] == playerResult[2][2] &&
            playerChosen[3][2] == playerResult[3][2] &&
            playerChosen[4][2] == playerResult[4][2]) {
            printf("Column 3 - %d\n", playerResult[0][2]);
        }
        if (playerChosen[0][3] == playerResult[0][3] &&
            playerChosen[1][3] == playerResult[1][3] &&
            playerChosen[2][3] == playerResult[2][3] &&
            playerChosen[3][3] == playerResult[3][3] &&
            playerChosen[4][3] == playerResult[4][3]) {
            printf("Column 4 - %d\n", playerResult[0][3]);
        }
        if (playerChosen[0][4] == playerResult[0][4] &&
            playerChosen[1][4] == playerResult[1][4] &&
            playerChosen[2][4] == playerResult[2][4] &&
            playerChosen[3][4] == playerResult[3][4] &&
            playerChosen[4][4] == playerResult[4][4]) {
            printf("Column 5 - %d\n", playerResult[0][4]);
        }
        if (playerChosen[0][0] == playerResult[0][0] &&
            playerChosen[1][1] == playerResult[1][1] &&
            playerChosen[2][2] == playerResult[2][2] &&
            playerChosen[3][3] == playerResult[3][3] &&
            playerChosen[4][4] == playerResult[4][4]) {
            printf("Diagonal 1 - %d\n", playerResult[0][0]);
        }
        if (playerChosen[0][4] == playerResult[0][4] &&
            playerChosen[1][3] == playerResult[1][3] &&
            playerChosen[2][2] == playerResult[2][2] &&
            playerChosen[3][1] == playerResult[3][1] &&
            playerChosen[4][0] == playerResult[4][0]) {
            printf("Diagonal 2 - %d\n", playerResult[0][4]);
        }
    }

    printf("\n\nGames Played: %d\n\n", gameCount + 1);

    gameCount++;

    return 0;
}