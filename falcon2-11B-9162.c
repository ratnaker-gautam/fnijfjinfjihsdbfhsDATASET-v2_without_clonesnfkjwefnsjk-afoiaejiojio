//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define INVALID_POS -1

typedef struct {
    int row, col;
    char direction;
} coord;

int main() {
    srand(time(NULL));

    int rows, cols;
    printf("Enter the dimensions of the grid: ");
    scanf("%d %d", &rows, &cols);

    coord grid[rows][cols];

    printf("Enter the starting coordinates: ");
    scanf("%d %d", &grid[0][0].row, &grid[0][0].col);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int r = rand() % rows;
            int c = rand() % cols;
            while (grid[r][c].row!= INVALID_POS) {
                r = rand() % rows;
                c = rand() % cols;
            }
            grid[r][c].row = i;
            grid[r][c].col = j;
        }
    }

    printf("Space adventure game\n");
    printf("You are on row %d, column %d\n", grid[0][0].row, grid[0][0].col);

    coord current = grid[0][0];

    while (1) {
        printf("Enter direction (N, S, E, W): ");
        char direction;
        scanf(" %c", &direction);

        if (direction == 'N') {
            if (current.row!= INVALID_POS) {
                int row = current.row;
                int col = current.col;
                while (row > 0 && grid[row-1][col].row!= INVALID_POS) {
                    row--;
                }
                if (row == 0) {
                    row = current.row;
                    col = current.col;
                    while (row < rows-1 && grid[row+1][col].row!= INVALID_POS) {
                        row++;
                    }
                }
                current.row = row;
                current.col = col;
            } else {
                printf("You cannot go north from this position.\n");
            }
        } else if (direction == 'S') {
            if (current.row!= INVALID_POS) {
                int row = current.row;
                int col = current.col;
                while (row < rows-1 && grid[row+1][col].row!= INVALID_POS) {
                    row++;
                }
                if (row == rows-1) {
                    row = current.row;
                    col = current.col;
                    while (row > 0 && grid[row-1][col].row!= INVALID_POS) {
                        row--;
                    }
                }
                current.row = row;
                current.col = col;
            } else {
                printf("You cannot go south from this position.\n");
            }
        } else if (direction == 'E') {
            if (current.col!= INVALID_POS) {
                int row = current.row;
                int col = current.col;
                while (col < cols-1 && grid[row][col+1].col!= INVALID_POS) {
                    col++;
                }
                if (col == cols-1) {
                    col = current.col;
                    row = current.row;
                    while (col > 0 && grid[row][col-1].col!= INVALID_POS) {
                        col--;
                    }
                }
                current.row = row;
                current.col = col;
            } else {
                printf("You cannot go east from this position.\n");
            }
        } else if (direction == 'W') {
            if (current.col!= INVALID_POS) {
                int row = current.row;
                int col = current.col;
                while (col > 0 && grid[row][col-1].col!= INVALID_POS) {
                    col--;
                }
                if (col == 0) {
                    col = current.col;
                    row = current.row;
                    while (col < cols-1 && grid[row][col+1].col!= INVALID_POS) {
                        col++;
                    }
                }
                current.row = row;
                current.col = col;
            } else {
                printf("You cannot go west from this position.\n");
            }
        } else {
            printf("Invalid direction\n");
        }

        printf("You are now on row %d, column %d\n", current.row, current.col);
    }

    return 0;
}