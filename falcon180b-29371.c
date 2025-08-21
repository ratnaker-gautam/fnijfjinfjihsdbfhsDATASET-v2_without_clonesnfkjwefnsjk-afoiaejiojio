//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

int main() {
    int board[SIZE][SIZE] = {0};
    int moves = 0;
    int flag = 0;
    int x, y, value, match = 0;
    int choice;
    int player = 1;
    srand(time(NULL));

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 10 + 1;
        }
    }

    while (!flag) {
        system("clear");
        printf("Player %d's Turn\n", player);
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j]!= 0) {
                    printf(" %d ", board[i][j]);
                } else {
                    printf("   ");
                }
            }
            printf("\n");
        }

        moves++;

        printf("Enter your choice: ");
        scanf("%d", &choice);

        x = (choice - 1) / SIZE;
        y = (choice - 1) % SIZE;

        if (board[x][y] == 0) {
            printf("Invalid choice. Try again.\n");
            continue;
        }

        if (player == 1) {
            board[x][y] = -1;
        } else {
            board[x][y] = -2;
        }

        player = (player == 1)? 2 : 1;

        match = 0;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == -1) {
                    x = i;
                    y = j;
                } else if (board[i][j] == -2) {
                    match = 1;
                    break;
                }
            }
            if (match) {
                break;
            }
        }

        if (!match) {
            printf("No match found.\n");
        } else {
            printf("Match found!\n");
        }

        if (moves == (2 * SIZE * SIZE)) {
            flag = 1;
            printf("Game Over! Player %d wins!\n", player);
        }
    }

    return 0;
}