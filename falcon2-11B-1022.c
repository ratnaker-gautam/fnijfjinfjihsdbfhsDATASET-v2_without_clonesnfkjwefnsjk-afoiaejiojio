//Falcon2-11B DATASET v1.0 Category: Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int rows = 10;
    int cols = 10;
    int board[rows][cols];

    printf("Welcome to the Peaceful Game of Peaks and Valleys!\n");
    printf("Each row represents a mountain range, and each column represents a valley.\n");
    printf("Your goal is to make sure that each mountain range is higher than the valley below it.\n");
    printf("Ready to play? Press enter to start.\n");
    getchar();

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            board[i][j] = rand() % 2; // 0 is a valley, 1 is a peak
        }
    }

    printf("Here is the initial board:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    int moves = 0;
    while (moves < rows * cols) {
        int row = rand() % rows;
        int col = rand() % cols;

        if (board[row][col] == 0) {
            board[row][col] = 1;
            moves++;
        } else if (board[row][col] == 1) {
            board[row][col] = 0;
            moves--;
        }

        if (moves >= rows * cols) {
            printf("You win!\n");
            break;
        }

        printf("Moves made: %d\n", moves);
        printf("Board:\n");
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}