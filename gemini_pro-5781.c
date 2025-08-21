//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo board size
#define SIZE 5

// Function to initialize the bingo board
void initBoard(int board[][SIZE])
{
    // Random number seed
    srand(time(NULL));

    // Loop through the board and generate random numbers
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            board[i][j] = rand() % 99 + 1;
        }
    }
}

// Function to print the bingo board
void printBoard(int board[][SIZE])
{
    printf("B I N G O\n\n");
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            printf("%3d ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if a number is on the bingo board
int checkNumber(int board[][SIZE], int num)
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (board[i][j] == num)
            {
                return 1;
            }
        }
    }
    return 0;
}

// Function to play the bingo game
void playBingo(int board[][SIZE])
{
    // Initialize the random number generator
    srand(time(NULL));

    // Loop until a winner is declared
    while (1)
    {
        // Generate a random number
        int num = rand() % 99 + 1;

        // Print the number
        printf("Number: %d\n", num);

        // Check if the number is on the board
        if (checkNumber(board, num))
        {
            // Update the board
            for (int i = 0; i < SIZE; i++)
            {
                for (int j = 0; j < SIZE; j++)
                {
                    if (board[i][j] == num)
                    {
                        board[i][j] = -1;
                    }
                }
            }

            // Print the updated board
            printBoard(board);

            // Check if the player has won
            int won = 1;
            for (int i = 0; i < SIZE; i++)
            {
                int rowWin = 1;
                int colWin = 1;
                for (int j = 0; j < SIZE; j++)
                {
                    if (board[i][j] != -1)
                    {
                        rowWin = 0;
                    }
                    if (board[j][i] != -1)
                    {
                        colWin = 0;
                    }
                }
                if (rowWin || colWin)
                {
                    won = 1;
                    break;
                }
                else
                {
                    won = 0;
                }
            }

            if (won)
            {
                // Declare the winner
                printf("You win!\n");
                break;
            }
        }
        else
        {
            // The number is not on the board
            printf("Number not found!\n");
        }
    }
}

int main()
{
    // Initialize the bingo board
    int board[SIZE][SIZE];
    initBoard(board);

    // Print the bingo board
    printBoard(board);

    // Play the bingo game
    playBingo(board);

    return 0;
}