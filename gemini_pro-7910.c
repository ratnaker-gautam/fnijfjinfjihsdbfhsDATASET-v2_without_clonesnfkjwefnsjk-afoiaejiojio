//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdint.h>

typedef struct _cell {
	uint8_t cell_type;  /* 0=empty, 1=peg, 2=hole */
	uint8_t cell_id;    /* Unique identifier for peg or hole */
	uint8_t cell_row;   /* Row number (0..7) */
	uint8_t cell_col;   /* Column number (0..7) */
	uint8_t cell_src;   /* Source hole for moves */
	uint8_t cell_dst;   /* Destination hole for moves */
	uint8_t cell_move;  /* Direction of move */
} cell_t;

typedef struct _table {
	uint8_t table_size;  /* Size of table (8 for 8x8) */
	cell_t table_grid[8][8];  /* Game board */
	uint8_t table_pegs;  /* Number of pegs */
	uint8_t table_holes;  /* Number of holes */
	uint8_t table_moves;  /* Number of moves */
} table_t;

static cell_t empty_cell = {0, 0, 0, 0, 0, 0, 0};

static void init_table(table_t *table)
{
	uint8_t row, col;

	table->table_size = 8;
	table->table_pegs = 32;
	table->table_holes = 0;
	table->table_moves = 0;

	for (row = 0; row < table->table_size; row++) {
		for (col = 0; col < table->table_size; col++) {
			if ((row == 3 && (col == 3 || col == 4)) ||
			    (row == 4 && (col == 3 || col == 4))) {
				table->table_grid[row][col] = empty_cell;
				table->table_holes++;
			} else {
				table->table_grid[row][col].cell_type = 1;
				table->table_grid[row][col].cell_id = (row * table->table_size) + col;
				table->table_grid[row][col].cell_row = row;
				table->table_grid[row][col].cell_col = col;
				table->table_grid[row][col].cell_src = 0;
				table->table_grid[row][col].cell_dst = 0;
				table->table_grid[row][col].cell_move = 0;
			}
		}
	}
}

static void print_table(table_t *table)
{
	uint8_t row, col;

	for (row = 0; row < table->table_size; row++) {
		for (col = 0; col < table->table_size; col++) {
			printf("%c ", table->table_grid[row][col].cell_type ? 'O' : 'X');
		}
		printf("\n");
	}
}

static uint8_t get_valid_moves(table_t *table, cell_t *cell)
{
	uint8_t valid_moves = 0;

	if (cell->cell_type == 1) {
		if (cell->cell_row > 1 && table->table_grid[cell->cell_row - 1][cell->cell_col].cell_type == 0 &&
		    table->table_grid[cell->cell_row - 2][cell->cell_col].cell_type == 0) {
			valid_moves |= 1;
		}
		if (cell->cell_row < table->table_size - 2 &&
		    table->table_grid[cell->cell_row + 1][cell->cell_col].cell_type == 0 &&
		    table->table_grid[cell->cell_row + 2][cell->cell_col].cell_type == 0) {
			valid_moves |= 2;
		}
		if (cell->cell_col > 1 && table->table_grid[cell->cell_row][cell->cell_col - 1].cell_type == 0 &&
		    table->table_grid[cell->cell_row][cell->cell_col - 2].cell_type == 0) {
			valid_moves |= 4;
		}
		if (cell->cell_col < table->table_size - 2 &&
		    table->table_grid[cell->cell_row][cell->cell_col + 1].cell_type == 0 &&
		    table->table_grid[cell->cell_row][cell->cell_col + 2].cell_type == 0) {
			valid_moves |= 8;
		}
	}

	return valid_moves;
}

static uint8_t get_random_move(uint8_t valid_moves)
{
	uint8_t move;

	do {
		move = rand() % 8;
	} while (!(valid_moves & (1 << move)));

	return move;
}

static uint8_t make_move(table_t *table, cell_t *cell, uint8_t move)
{
	uint8_t row, col;

	switch (move) {
	case 1:
		row = cell->cell_row - 1;
		col = cell->cell_col;
		break;
	case 2:
		row = cell->cell_row + 1;
		col = cell->cell_col;
		break;
	case 4:
		row = cell->cell_row;
		col = cell->cell_col - 1;
		break;
	case 8:
		row = cell->cell_row;
		col = cell->cell_col + 1;
		break;
	default:
		return 0;
	}

	if (table->table_grid[row][col].cell_type == 0 &&
	    table->table_grid[row + (row - cell->cell_row) / 2][col + (col - cell->cell_col) / 2].cell_type ==
		    1) {
		table->table_grid[cell->cell_row][cell->cell_col].cell_type = 0;
		table->table_grid[row + (row - cell->cell_row) / 2][col + (col - cell->cell_col) / 2].cell_type = 0;
		table->table_grid[row][col].cell_type = 1;
		table->table_pegs--;
		table->table_holes++;
		table->table_moves++;
		return 1;
	}

	return 0;
}

static uint8_t solve_table(table_t *table)
{
	cell_t *cell;
	uint8_t i, valid_moves;

	for (i = 0; i < 8; i++) {
		cell = &table->table_grid[i / 8][i % 8];
		valid_moves = get_valid_moves(table, cell);
		if (valid_moves) {
			if (solve_table(table)) {
				return 1;
			} else {
				make_move(table, cell, get_random_move(valid_moves));
			}
		}
	}

	return table->table_pegs == 1;
}

int main(void)
{
	table_t table;

	srand(time(NULL));

	init_table(&table);
	print_table(&table);

	if (solve_table(&table)) {
		printf("Solved!\n");
	} else {
		printf("No solution found.\n");
	}

	print_table(&table);

	return 0;
}