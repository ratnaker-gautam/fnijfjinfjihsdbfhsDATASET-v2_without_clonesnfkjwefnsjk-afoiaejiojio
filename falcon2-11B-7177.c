//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_bingo(int board[5][5], int row, int column) {
    printf("BINGO! Row: %d, Column: %d\n", row, column);
}

int main() {
    int board[5][5] = {
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };

    srand(time(NULL));

    for (int i = 0; i < 25; i++) {
        int random_row = rand() % 5;
        int random_column = rand() % 5;

        if (board[random_row][random_column] == 0) {
            board[random_row][random_column] = i + 1;
            if (is_bingo(board, random_row, random_column)) {
                print_bingo(board, random_row, random_column);
                break;
            }
        }
    }

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}

int is_bingo(int board[5][5], int row, int column) {
    int count = 0;
    for (int i = 0; i < 5; i++) {
        if (board[i][column] == row + 1) {
            count++;
        }
    }

    if (count == 5) {
        return 1;
    }

    for (int i = 0; i < 5; i++) {
        if (board[row][i] == column + 1) {
            count++;
        }
    }

    if (count == 5) {
        return 1;
    }

    return 0;
}