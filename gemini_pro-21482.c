//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Dimensions of the game board
#define WIDTH 80
#define HEIGHT 24

// Character representing a living cell
#define ALIVE 'O'

// Character representing a dead cell
#define DEAD ' '

// Number of generations to simulate
#define GENERATIONS 20

// Function to initialize the game board with random values
void initializeBoard(char board[][WIDTH])
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            // Generate a random number between 0 and 1
            int random = rand() % 2;

            // If the random number is 1, set the cell to alive
            if (random)
            {
                board[i][j] = ALIVE;
            }
            // Otherwise, set the cell to dead
            else
            {
                board[i][j] = DEAD;
            }
        }
    }
}

// Function to print the game board at a given generation
void printBoard(char board[][WIDTH], int generation)
{
    printf("Generation %d:\n", generation);

    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }

    printf("\n");
}

// Function to calculate the number of living neighbors for a given cell
int countLivingNeighbors(char board[][WIDTH], int i, int j)
{
    int count = 0;

    // Check the 8 surrounding cells
    for (int k = -1; k <= 1; k++)
    {
        for (int l = -1; l <= 1; l++)
        {
            // Skip the current cell
            if (k == 0 && l == 0)
            {
                continue;
            }

            // Check if the neighboring cell is within the bounds of the board
            if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH)
            {
                // Increment the count if the neighboring cell is alive
                if (board[i + k][j + l] == ALIVE)
                {
                    count++;
                }
            }
        }
    }

    return count;
}

// Function to update the game board to the next generation
void updateBoard(char board[][WIDTH])
{
    // Create a temporary board to store the updated values
    char tempBoard[HEIGHT][WIDTH];

    // Loop through each cell in the game board
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            // Count the number of living neighbors for the current cell
            int livingNeighbors = countLivingNeighbors(board, i, j);

            // Apply the rules of the Game of Life
            if (board[i][j] == ALIVE)
            {
                // An alive cell with 2 or 3 living neighbors survives
                if (livingNeighbors == 2 || livingNeighbors == 3)
                {
                    tempBoard[i][j] = ALIVE;
                }
                // Otherwise, the cell dies
                else
                {
                    tempBoard[i][j] = DEAD;
                }
            }
            else
            {
                // A dead cell with exactly 3 living neighbors is reborn
                if (livingNeighbors == 3)
                {
                    tempBoard[i][j] = ALIVE;
                }
                // Otherwise, the cell remains dead
                else
                {
                    tempBoard[i][j] = DEAD;
                }
            }
        }
    }

    // Copy the updated values from the temporary board to the original board
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            board[i][j] = tempBoard[i][j];
        }
    }
}

int main()
{
    // Set the random seed
    srand(time(NULL));

    // Create the game board
    char board[HEIGHT][WIDTH];

    // Initialize the game board with random values
    initializeBoard(board);

    // Print the initial game board
    printBoard(board, 0);

    // Simulate the Game of Life for the specified number of generations
    for (int i = 1; i <= GENERATIONS; i++)
    {
        // Update the game board to the next generation
        updateBoard(board);

        // Print the game board at the current generation
        printBoard(board, i);
    }

    return 0;
}