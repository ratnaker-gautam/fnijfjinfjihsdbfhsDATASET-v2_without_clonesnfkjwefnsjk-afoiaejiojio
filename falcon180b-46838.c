//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

int main() {
    int board[ROWS][COLS] = {0};
    int playerScore = 0, computerScore = 0;
    int playerTurn = 1;
    int choice;
    int flag = 0;
    int i, j;

    srand(time(NULL));

    // Initialize the board with random numbers
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 10;
        }
    }

    while (1) {
        system("clear");
        printf("Player 1 Score: %d\n", playerScore);
        printf("Computer Score: %d\n", computerScore);
        printf("Player %d's Turn\n", playerTurn);
        displayBoard(board);

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        i = choice / COLS;
        j = choice % COLS;

        if (board[i][j]!= 0) {
            if (playerTurn == 1) {
                playerScore += board[i][j];
                board[i][j] = 0;
            } else {
                computerScore += board[i][j];
                board[i][j] = 0;
            }
            flag = 1;
        } else {
            printf("Invalid Choice! Try Again.\n");
        }

        if (flag) {
            flag = 0;
            playerTurn =!playerTurn;
        }

        if (playerScore == 16 || computerScore == 16) {
            break;
        }
    }

    if (playerScore > computerScore) {
        printf("\nPlayer 1 Wins!\n");
    } else if (computerScore > playerScore) {
        printf("\nComputer Wins!\n");
    } else {
        printf("\nIt's a Draw!\n");
    }

    return 0;
}

void displayBoard(int board[ROWS][COLS]) {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}