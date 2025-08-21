//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int **board = NULL;
    int rows, cols;
    int generation = 0;

    // Allocate memory for the board
    board = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++)
    {
        board[i] = (int*)malloc(cols * sizeof(int));
    }

    // Initialize the board
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            board[r][c] = 0;
        }
    }

    // Game loop
    while (1)
    {
        // Calculate the next generation
        calculateNextGeneration(board, rows, cols);

        // Print the board
        printBoard(board, rows, cols);

        // Increment the generation
        generation++;

        // Check if the game is over
        if (checkGameOver(board, rows, cols))
        {
            break;
        }

        // Pause
        sleep(1);
    }

    // Free memory
    for (int r = 0; r < rows; r++)
    {
        free(board[r]);
    }
    free(board);

    return 0;
}

void calculateNextGeneration(int **board, int rows, int cols)
{
    // Calculate the number of neighbors for each cell
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            int neighbors = 0;
            // Check the cells to the left
            if (c - 1 >= 0)
            {
                neighbors++;
            }
            // Check the cells above
            if (r - 1 >= 0)
            {
                neighbors++;
            }
            // Check the cells to the right
            if (c + 1 < cols)
            {
                neighbors++;
            }
            // Check the cells below
            if (r + 1 < rows)
            {
                neighbors++;
            }

            // Update the cell's next state
            board[r][c] = calculateCellState(neighbors);
        }
    }
}

void printBoard(int **board, int rows, int cols)
{
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }
}

int checkGameOver(int **board, int rows, int cols)
{
    // Check if any cells are still alive
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            if (board[r][c] > 0)
            {
                return 0;
            }
        }
    }

    // No cells are alive, game over
    return 1;
}

int calculateCellState(int neighbors)
{
    // If the cell is alive and has 2 or 3 neighbors, it survives
    if (neighbors == 2 || neighbors == 3)
    {
        return 1;
    }
    // Otherwise, it dies
    else
    {
        return 0;
    }
}