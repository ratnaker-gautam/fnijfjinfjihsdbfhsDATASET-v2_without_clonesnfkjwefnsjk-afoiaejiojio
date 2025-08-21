//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLUMNS 100

typedef struct {
    int row;
    int column;
} Cell;

typedef struct {
    Cell start;
    Cell end;
} Maze;

typedef struct {
    int rows;
    int columns;
    Cell cells[MAX_ROWS][MAX_COLUMNS];
} Board;

void initialize_maze(Maze *maze) {
    maze->start.row = 0;
    maze->start.column = 0;

    maze->end.row = maze->start.row;
    maze->end.column = maze->start.column;
}

void initialize_board(Board *board) {
    board->rows = MAX_ROWS;
    board->columns = MAX_COLUMNS;

    for (int i = 0; i < board->rows; i++) {
        for (int j = 0; j < board->columns; j++) {
            board->cells[i][j].row = -1;
            board->cells[i][j].column = -1;
        }
    }
}

void add_cell_to_board(Board *board, Cell cell) {
    board->cells[cell.row][cell.column].row = cell.row;
    board->cells[cell.row][cell.column].column = cell.column;
}

void print_board(Board *board) {
    for (int i = 0; i < board->rows; i++) {
        for (int j = 0; j < board->columns; j++) {
            if (board->cells[i][j].row!= -1) {
                printf("%c ", board->cells[i][j].row + 'A');
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
}

int main() {
    Maze maze;
    Board board;

    initialize_maze(&maze);
    initialize_board(&board);

    add_cell_to_board(&board, maze.start);
    add_cell_to_board(&board, maze.end);

    print_board(&board);

    return 0;
}