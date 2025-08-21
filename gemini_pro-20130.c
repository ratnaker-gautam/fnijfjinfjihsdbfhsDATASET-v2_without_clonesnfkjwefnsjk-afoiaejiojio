//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9

void print_board(int board[N][N]) {
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			printf("%d ", board[i][j]);
		}
		printf("\n");
	}
}

int find_empty_cell(int board[N][N], int* row, int* col) {
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			if (board[i][j] == 0) {
				*row = i;
				*col = j;
				return 1;
			}
		}
	}
	return 0;
}

int is_valid(int board[N][N], int row, int col, int num) {
	for (int i = 0; i < N; i++) {
		if (board[i][col] == num) {
			return 0;
		}
	}
	for (int j = 0; j < N; j++) {
		if (board[row][j] == num) {
			return 0;
		}
	}
	int box_row = row / 3;
	int box_col = col / 3;
	for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
		for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
			if (board[i][j] == num) {
				return 0;
			}
		}
	}
	return 1;
}

int solve_sudoku(int board[N][N]) {
	int row, col;
	if (!find_empty_cell(board, &row, &col)) {
		return 1;
	}
	for (int i = 1; i <= N; i++) {
		if (is_valid(board, row, col, i)) {
			board[row][col] = i;
			if (solve_sudoku(board)) {
				return 1;
			}
			board[row][col] = 0;
		}
	}
	return 0;
}

int main() {
	int board[N][N] = {
		{5, 3, 0, 0, 7, 0, 0, 0, 0},
		{6, 0, 0, 1, 9, 5, 0, 0, 0},
		{0, 9, 8, 0, 0, 0, 0, 6, 0},
		{8, 0, 0, 0, 6, 0, 0, 0, 3},
		{4, 0, 0, 8, 0, 3, 0, 0, 1},
		{7, 0, 0, 0, 2, 0, 0, 0, 6},
		{0, 6, 0, 0, 0, 0, 2, 8, 0},
		{0, 0, 0, 4, 1, 9, 0, 0, 5},
		{0, 0, 0, 0, 8, 0, 0, 7, 9}
	};
	if (solve_sudoku(board)) {
		print_board(board);
	} else {
		printf("No solution exists.\n");
	}
	return 0;
}