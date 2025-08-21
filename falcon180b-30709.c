//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define SIZE 10

int main() {
    int board[SIZE][SIZE] = {{0}};
    int row, col;
    int count = 0;
    char play;
    srand(time(0));
    printf("Welcome to Minesweeper!\n");
    printf("Press any key to start...\n");
    getchar();
    for (row = 0; row < SIZE; ++row) {
        for (col = 0; col < SIZE; ++col) {
            if (rand() % 2 == 0) {
                board[row][col] = -1;
            }
        }
    }
    while (1) {
        system("clear");
        for (row = 0; row < SIZE; ++row) {
            for (col = 0; col < SIZE; ++col) {
                if (board[row][col] == -1) {
                    printf("*");
                } else {
                    printf("%d", board[row][col]);
                }
            }
            printf("\n");
        }
        printf("Press a key to reveal a tile...\n");
        play = getchar();
        if (play == 'a' || play == 'A') {
            if (count == SIZE * SIZE) {
                printf("Congratulations! You've won!\n");
                break;
            }
            row = rand() % SIZE;
            col = rand() % SIZE;
            if (board[row][col] == -1) {
                printf("You've hit a mine! Game over.\n");
                break;
            } else {
                if (board[row][col] == 0) {
                    printf("You've revealed an empty tile.\n");
                } else {
                    printf("You've revealed a tile with %d mines nearby.\n", board[row][col]);
                }
            }
            ++count;
        } else {
            printf("Invalid input. Please try again.\n");
        }
    }
    return 0;
}