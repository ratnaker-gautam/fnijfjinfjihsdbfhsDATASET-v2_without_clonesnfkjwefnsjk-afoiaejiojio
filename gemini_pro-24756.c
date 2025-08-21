//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9

/*
 * The Sudoku board.
 */
int board[N][N];

/*
 * The possible values for each cell.
 */
int possibilities[N][N][N];

/*
 * The number of possible values for each cell.
 */
int num_possibilities[N][N];

/*
 * The stack of cells to be processed.
 */
int stack[N * N];
int stack_top = 0;

/*
 * Push a cell onto the stack.
 */
void push(int row, int col)
{
	stack[stack_top++] = row * N + col;
}

/*
 * Pop a cell from the stack.
 */
int pop(void)
{
	return stack[--stack_top];
}

/*
 * Is the cell empty?
 */
int is_empty(int row, int col)
{
	return board[row][col] == 0;
}

/*
 * Is the cell a possible value?
 */
int is_possible(int row, int col, int value)
{
	return possibilities[row][col][value - 1] != 0;
}

/*
 * Remove a possible value from the cell.
 */
void remove_possibility(int row, int col, int value)
{
	possibilities[row][col][value - 1] = 0;
	num_possibilities[row][col]--;
}

/*
 * Solve the Sudoku puzzle.
 */
int solve(void)
{
	int row, col, value;

	/*
	 * Push the first empty cell onto the stack.
	 */
	for (row = 0; row < N; row++) {
		for (col = 0; col < N; col++) {
			if (is_empty(row, col)) {
				push(row, col);
				break;
			}
		}
	}

	/*
	 * While the stack is not empty, pop a cell and try to fill it.
	 */
	while (stack_top > 0) {
		int cell = pop();
		row = cell / N;
		col = cell % N;

		/*
		 * If the cell has no possible values, backtrack.
		 */
		if (num_possibilities[row][col] == 0) {
			continue;
		}

		/*
		 * Try each possible value for the cell.
		 */
		for (value = 1; value <= N; value++) {
			if (is_possible(row, col, value)) {
				/*
				 * Fill the cell with the value.
				 */
				board[row][col] = value;

				/*
				 * Remove the value from the possibilities for the row, column, and box.
				 */
				int i, j;
				for (i = 0; i < N; i++) {
					remove_possibility(row, i, value);
					remove_possibility(i, col, value);
				}
				int box_row = row / 3;
				int box_col = col / 3;
				for (i = box_row * 3; i < box_row * 3 + 3; i++) {
					for (j = box_col * 3; j < box_col * 3 + 3; j++) {
						remove_possibility(i, j, value);
					}
				}

				/*
				 * Push the next empty cell onto the stack.
				 */
				for (i = 0; i < N; i++) {
					for (j = 0; j < N; j++) {
						if (is_empty(i, j)) {
							push(i, j);
							break;
						}
					}
				}

				/*
				 * If the puzzle is solved, return true.
				 */
				if (stack_top == 0) {
					return 1;
				}

				/*
				 * If the puzzle is not solved, backtrack.
				 */
				board[row][col] = 0;
				for (i = 0; i < N; i++) {
					possibilities[row][i][value - 1] = 1;
					possibilities[i][col][value - 1] = 1;
				}
				for (i = box_row * 3; i < box_row * 3 + 3; i++) {
					for (j = box_col * 3; j < box_col * 3 + 3; j++) {
						possibilities[i][j][value - 1] = 1;
					}
				}
			}
		}
	}

	/*
	 * The puzzle is unsolvable.
	 */
	return 0;
}

/*
 * Print the Sudoku puzzle.
 */
void print_board(void)
{
	int i, j;

	for (i = 0; i < N; i++) {
		for (j = 0; j < N; j++) {
			printf("%d ", board[i][j]);
		}
		printf("\n");
	}
}

/*
 * Main function.
 */
int main(void)
{
	/*
	 * Initialize the Sudoku board.
	 */
	int i, j, k;
	for (i = 0; i < N; i++) {
		for (j = 0; j < N; j++) {
			board[i][j] = 0;
			for (k = 0; k < N; k++) {
				possibilities[i][j][k] = 1;
			}
			num_possibilities[i][j] = N;
		}
	}

	/*
	 * Read the Sudoku puzzle from the user.
	 */
	for (i = 0; i < N; i++) {
		for (j = 0; j < N; j++) {
			scanf("%d", &board[i][j]);
			if (board[i][j] != 0) {
				for (k = 0; k < N; k++) {
					if (k + 1 != board[i][j]) {
						possibilities[i][j][k] = 0;
						num_possibilities[i][j]--;
					}
				}
			}
		}
	}

	/*
	 * Solve the Sudoku puzzle.
	 */
	if (solve()) {
		/*
		 * Print the solved Sudoku puzzle.
		 */
		print_board();
	} else {
		/*
		 * The Sudoku puzzle is unsolvable.
		 */
		printf("The Sudoku puzzle is unsolvable.\n");
	}

	return 0;
}