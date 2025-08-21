//Falcon-180B DATASET v1.0 Category: Table Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    int board[SIZE][SIZE], player = 1, computer = 2, empty = 0, i, j, k, l, count = 0, flag = 0, choice;
    char again;

    srand(time(0));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = empty;
        }
    }

    do {
        system("clear");
        printf("Player 1: X and Player 2: O\n\n");
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (board[i][j] == empty)
                    printf(" %d ", (i * SIZE) + j + 1);
                else if (board[i][j] == player)
                    printf(" X ");
                else
                    printf(" O ");
            }
            printf("\n");
        }

        if (player % 2 == 0) {
            computer = 2;
        } else {
            computer = 1;
        }

        flag = 0;

        while (flag == 0) {
            i = rand() % SIZE;
            j = rand() % SIZE;

            if (board[i][j] == empty) {
                board[i][j] = computer;
                flag = 1;
            }
        }

        count++;

        if (count == SIZE * SIZE) {
            printf("\nGame Draw\n");
            break;
        }

        if (player % 2 == 0) {
            player = 2;
        } else {
            player = 1;
        }
    } while (1);

    return 0;
}