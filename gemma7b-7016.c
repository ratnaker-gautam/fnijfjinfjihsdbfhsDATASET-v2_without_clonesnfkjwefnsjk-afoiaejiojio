//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int **board = NULL;
    int rows, cols;

    printf("Enter the number of rows: ");
    scanf("%d", &rows);

    printf("Enter the number of columns: ");
    scanf("%d", &cols);

    board = (int **)malloc(rows * sizeof(int *));
    for (int r = 0; r < rows; r++)
    {
        board[r] = (int *)malloc(cols * sizeof(int));
    }

    // Initialize the board
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            board[r][c] = 0;
        }
    }

    // Play the game
    int generation = 0;
    while (1)
    {
        // Calculate the next generation
        calculateNextGeneration(board, rows, cols);

        // Print the next generation
        printBoard(board, rows, cols);

        // Check if the game is over
        if (isGameOver(board, rows, cols))
        {
            break;
        }

        // Increment the generation
        generation++;
    }

    // Free the memory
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
            int numNeighbors = calculateNumNeighbors(board, rows, cols, r, c);

            // Apply the Game of Life rules
            if (numNeighbors == 3)
            {
                board[r][c] = 1;
            }
            else if (numNeighbors == 2)
            {
                board[r][c] = board[r][c];
            }
            else
            {
                board[r][c] = 0;
            }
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

int isGameOver(int **board, int rows, int cols)
{
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            if (board[r][c] == 0)
            {
                return 0;
            }
        }
    }

    return 1;
}

int calculateNumNeighbors(int **board, int rows, int cols, int r, int c)
{
    int numNeighbors = 0;

    // Check the cell above
    if (r > 0)
    {
        numNeighbors++;
    }

    // Check the cell below
    if (r < rows - 1)
    {
        numNeighbors++;
    }

    // Check the cell to the left
    if (c > 0)
    {
        numNeighbors++;
    }

    // Check the cell to the right
    if (c < cols - 1)
    {
        numNeighbors++;
    }

    // Check the cell diagonally above-right
    if (r > 0 && c < cols - 1)
    {
        numNeighbors++;
    }

    // Check the cell diagonally below-right
    if (r < rows - 1 && c < cols - 1)
    {
        numNeighbors++;
    }

    // Check the cell diagonally above-left
    if (r > 0 && c > 0)
    {
        numNeighbors++;
    }

    // Check the cell diagonally below-left
    if (r < rows - 1 && c > 0)
    {
        numNeighbors++;
    }

    return numNeighbors;
}