//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define BOARD_SIZE 100
#define STARTING_PERCENTAGE 0.8

int main() {
    int board[BOARD_SIZE][BOARD_SIZE];
    int board_count = 0;
    int occupied_count = 0;
    int total_count = 0;
    int random_number;
    int next_row;
    int next_col;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
            total_count++;
        }
    }

    srand(time(NULL));
    while (occupied_count < BOARD_SIZE * BOARD_SIZE) {
        random_number = (int)(rand() * 100) + 1;
        if (random_number > STARTING_PERCENTAGE) {
            occupied_count++;
            board[rand() % BOARD_SIZE][rand() % BOARD_SIZE] = 1;
            next_row = rand() % BOARD_SIZE;
            next_col = rand() % BOARD_SIZE;
            while (board[next_row][next_col] == 1) {
                next_row = rand() % BOARD_SIZE;
                next_col = rand() % BOARD_SIZE;
            }
            board[next_row][next_col] = 1;
            board_count++;
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    printf("Board count: %d\n", board_count);
    printf("Occupied count: %d\n", occupied_count);
    printf("Total count: %d\n", total_count);
    printf("Occupied percentage: %f\n", (double)occupied_count / total_count);

    return 0;
}