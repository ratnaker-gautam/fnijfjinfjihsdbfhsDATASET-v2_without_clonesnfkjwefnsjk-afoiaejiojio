//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    srand(time(NULL));

    int board[9][9] = {
        {1, 2, 3, 4, 5, 6, 7, 8, 9},
        {10, 11, 12, 13, 14, 15, 16, 17, 18},
        {19, 20, 21, 22, 23, 24, 25, 26, 27},
        {28, 29, 30, 31, 32, 33, 34, 35, 36},
        {37, 38, 39, 40, 41, 42, 43, 44, 45},
        {46, 47, 48, 49, 50, 51, 52, 53, 54},
        {55, 56, 57, 58, 59, 60, 61, 62, 63},
        {64, 65, 66, 67, 68, 69, 70, 71, 72},
        {73, 74, 75, 76, 77, 78, 79, 80, 81}
    };

    int current_player = 1;

    while (1) {
        printf("Player %d's turn!\n", current_player);

        int row = rand() % 9;
        int col = rand() % 9;

        printf("row: %d, col: %d\n", row, col);

        if (board[row][col]!= 0) {
            printf("You can't put a piece there!\n");
        } else {
            board[row][col] = current_player;
            printf("Placed a piece at (%d, %d)\n", row, col);

            if (current_player == 1) {
                current_player = 2;
            } else {
                current_player = 1;
            }
        }

        printf("-------------\n");

        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        printf("-------------\n");

        if (check_for_win(board, current_player)) {
            printf("Congratulations! You won!\n");
            break;
        }
    }

    return 0;
}

int check_for_win(int board[9][9], int player) {
    int horizontal_win = 0;
    int vertical_win = 0;
    int diagonal_win = 0;

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == player) {
                horizontal_win += check_horizontal(board, i, j);
                vertical_win += check_vertical(board, i, j);
                diagonal_win += check_diagonal(board, i, j);
            }
        }
    }

    if (horizontal_win >= 4) {
        printf("Player %d won horizontally!\n", player);
        return 1;
    } else if (vertical_win >= 4) {
        printf("Player %d won vertically!\n", player);
        return 1;
    } else if (diagonal_win >= 4) {
        printf("Player %d won diagonally!\n", player);
        return 1;
    }

    return 0;
}

int check_horizontal(int board[9][9], int row, int col) {
    int count = 0;

    for (int i = row; i < 9; i++) {
        if (board[i][col] == 0) {
            break;
        }
        count++;
    }

    return count;
}

int check_vertical(int board[9][9], int row, int col) {
    int count = 0;

    for (int i = col; i < 9; i++) {
        if (board[row][i] == 0) {
            break;
        }
        count++;
    }

    return count;
}

int check_diagonal(int board[9][9], int row, int col) {
    int count = 0;

    for (int i = row; i < 9; i++) {
        for (int j = col; j < 9; j++) {
            if (board[i][j] == 0) {
                break;
            }
            count++;
        }
    }

    return count;
}