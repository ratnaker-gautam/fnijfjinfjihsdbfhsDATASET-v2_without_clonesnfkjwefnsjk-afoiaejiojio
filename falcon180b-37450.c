//Falcon-180B DATASET v1.0 Category: Educational ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    int i, j, count = 0;
    char board[3][3] = { { '1', '2', '3' }, { '4', '5', '6' }, { '7', '8', '9' } };
    char mark;
    srand(time(0));

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }

    printf("Sudoku Board:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    while (count < SIZE * SIZE) {
        i = rand() % 3;
        j = rand() % 3;

        if (board[i][j]!= 0)
            continue;

        printf("Enter your move (row,col): ");
        scanf("%d%d", &i, &j);

        if (board[i][j]!= 0) {
            printf("Sorry the cell (%d,%d) is already filled with %d\n", i, j, board[i][j]);
            continue;
        }

        board[i][j] = mark;
        count++;

        printf("You entered %d in cell (%d,%d)\n", mark, i, j);

        if (count == SIZE * SIZE) {
            printf("Congratulations! You won the game.\n");
            exit(0);
        }
    }

    if (count!= SIZE * SIZE)
        printf("Sorry! You lose the game.\n");

    return 0;
}