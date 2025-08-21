//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: optimized
#include <stdio.h>

typedef struct {
    int val;
    int pos[9];
} cell;

int main() {
    cell board[9][9];
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j].val = 0;
            for (int k = 0; k < 9; k++) { board[i][j].pos[k] = k + 1; }
        }
    }

    // Read input
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) { scanf("%d", &board[i][j].val); }
    }

    int solved = 0;
    while (!solved) {
        solved = 1;
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (board[i][j].val != 0) { continue; }

                int count = 0;
                for (int k = 0; k < 9; k++) {
                    if (!board[i][k].val) { count++; }
                    if (!board[k][j].val) { count++; }
                }

                int box_row = i / 3;
                int box_col = j / 3;
                for (int k = box_row * 3; k < box_row * 3 + 3; k++) {
                    for (int l = box_col * 3; l < box_col * 3 + 3; l++) {
                        if (!board[k][l].val) { count++; }
                    }
                }

                if (count == 1) {
                    for (int k = 0; k < 9; k++) {
                        if (board[i][k].pos[board[i][k].val - 1] == 0) {
                            board[i][j].val = board[i][k].val;
                            board[i][j].pos[board[i][j].val - 1] = 0;
                            solved = 0;
                            break;
                        }
                        if (board[k][j].pos[board[k][j].val - 1] == 0) {
                            board[i][j].val = board[k][j].val;
                            board[i][j].pos[board[i][j].val - 1] = 0;
                            solved = 0;
                            break;
                        }
                        for (int l = box_row * 3; l < box_row * 3 + 3; l++) {
                            for (int m = box_col * 3; m < box_col * 3 + 3; m++) {
                                if (board[l][m].pos[board[l][m].val - 1] == 0) {
                                    board[i][j].val = board[l][m].val;
                                    board[i][j].pos[board[i][j].val - 1] = 0;
                                    solved = 0;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // Print result
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) { printf("%d ", board[i][j].val); }
        printf("\n");
    }

    return 0;
}