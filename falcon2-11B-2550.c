//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_board(int board[][5], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void shuffle(int arr[], int size) {
    int temp;
    for (int i = 0; i < size; i++) {
        int j = rand() % (i + 1);
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    int board[5][5];
    int size = 5;
    int game_over = 0;
    int won = 0;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            board[i][j] = rand() % 75 + 1;
        }
    }

    printf("Starting Bingo Game\n");
    print_board(board, size);

    while (!game_over) {
        printf("Round %d:\n", ++won);
        print_board(board, size);
        shuffle(board, size);
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                if (board[i][j] == 75) {
                    game_over = 1;
                    break;
                }
            }
            if (game_over == 1) {
                break;
            }
        }
    }

    printf("Congratulations! You won %d games\n", won);

    return 0;
}