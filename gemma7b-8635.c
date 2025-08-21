//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define SUDO_SIZE 9

#define EMPTY_SLOT 0

int main()
{
    int sudoku[SUDO_SIZE][SUDO_SIZE] = {{
        { EMPTY_SLOT, 5, 3, EMPTY_SLOT, 0, EMPTY_SLOT, 0, 0, 0 },
        { EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, 0, 0, EMPTY_SLOT, 0, 0, 0 },
        { EMPTY_SLOT, EMPTY_SLOT, 0, 0, 0, EMPTY_SLOT, EMPTY_SLOT, 0, 0 },
        { EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, 0, 0, EMPTY_SLOT, 0, 0, 0 },
        { EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, 0, EMPTY_SLOT, 0, 0, 0 },
        { EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, 0, EMPTY_SLOT, 0, 0, 0 },
        { EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, 0, EMPTY_SLOT, 0, 0, 0 },
        { EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, 0, 0, EMPTY_SLOT, 0, 0, 0 },
        { EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, EMPTY_SLOT, 0, EMPTY_SLOT, 0, 0, 0 }
    }};

    // Sudoku solver logic
    sudoku_solver(sudoku);

    // Print the solved sudoku
    for (int r = 0; r < SUDO_SIZE; r++)
    {
        for (int c = 0; c < SUDO_SIZE; c++)
        {
            printf("%d ", sudoku[r][c]);
        }
        printf("\n");
    }

    return 0;
}

void sudoku_solver(int sudoku[SUDO_SIZE][SUDO_SIZE])
{
    // Check if the sudoku is solved
    if (sudoku_is_solved(sudoku))
    {
        return;
    }

    // Iterate over the sudoku
    for (int r = 0; r < SUDO_SIZE; r++)
    {
        for (int c = 0; c < SUDO_SIZE; c++)
        {
            // If the slot is empty and the column is not full
            if (sudoku[r][c] == EMPTY_SLOT && sudoku_column_is_full(sudoku, r, c))
            {
                // Iterate over the rows
                for (int i = 0; i < SUDO_SIZE; i++)
                {
                    // If the row is not full and the box is not full
                    if (sudoku_row_is_full(sudoku, r, i) && sudoku_box_is_full(sudoku, r, c, i))
                    {
                        // Try a number for the slot
                        for (int n = 1; n <= 9; n++)
                        {
                            // If the number is not already used
                            if (sudoku[r][c] != n)
                            {
                                sudoku[r][c] = n;

                                // Recursively solve the sudoku
                                sudoku_solver(sudoku);

                                // If the sudoku is solved, reset the slot to EMPTY_SLOT
                                if (sudoku_is_solved(sudoku))
                                {
                                    sudoku[r][c] = EMPTY_SLOT;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

int sudoku_is_solved(int sudoku[SUDO_SIZE][SUDO_SIZE])
{
    for (int r = 0; r < SUDO_SIZE; r++)
    {
        for (int c = 0; c < SUDO_SIZE; c++)
        {
            // If the slot is empty, the sudoku is not solved
            if (sudoku[r][c] == EMPTY_SLOT)
            {
                return 0;
            }
        }
    }

    return 1;
}

int sudoku_column_is_full(int sudoku[SUDO_SIZE][SUDO_SIZE], int r, int c)
{
    for (int i = 0; i < SUDO_SIZE; i++)
    {
        // If the slot in the column is not empty, the column is not full
        if (sudoku[i][c] != EMPTY_SLOT)
        {
            return 0;
        }
    }

    return 1;
}

int sudoku_row_is_full(int sudoku[SUDO_SIZE][SUDO_SIZE], int r, int i)
{
    for (int j = 0; j < SUDO_SIZE; j++)
    {
        // If the slot in the row is not empty, the row is not full
        if (sudoku[r][j] != EMPTY_SLOT)
        {
            return 0;
        }
    }

    return 1;
}

int sudoku_box_is_full(int sudoku[SUDO_SIZE][SUDO_SIZE], int r, int c, int i)
{
    int box_r = r / 3;
    int box_c = c / 3;

    for (int b = box_r * 3; b < box_r * 3 + 3; b++)
    {
        for (int a = box_c * 3; a < box_c * 3 + 3; a++)
        {
            // If the slot in the box is not empty, the box is not full
            if (sudoku[b][a] != EMPTY_SLOT)
            {
                return 0;
            }
        }
    }

    return 1;
}