//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

void play_game(int size)
{
    int board[size];
    int i, j, move, winner = -1;

    // Initialize the board
    for (i = 0; i < size; i++)
    {
        board[i] = 0;
    }

    // Game loop
    while (!winner && board[size - 1] == 0)
    {
        // Get the player's move
        printf("Enter your move (1-%d): ", size);
        scanf("%d", &move);

        // Validate the move
        if (move < 1 || move > size)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the player's mark on the board
        if (board[move - 1] == 0)
        {
            board[move - 1] = 1;
        }
        else
        {
            printf("Move already made.\n");
            continue;
        }

        // Check if the player has won
        winner = check_winner(board, size);

        // Print the board
        print_board(board, size);

        // Next player's turn
    }

    // Print the winner or draw
    if (winner == 0)
    {
        printf("It's a draw!\n");
    }
    else
    {
        printf("Congratulations, %d! You won!\n", winner);
    }
}

int check_winner(int *board, int size)
{
    // Check rows
    for (int i = 0; i < size; i++)
    {
        if (board[i] == board[i + 1] && board[i] == board[i + 2] && board[i] != 0)
        {
            return board[i];
        }
    }

    // Check columns
    for (int j = 0; j < size; j++)
    {
        if (board[j] == board[j + 1] && board[j] == board[j + 2] && board[j] != 0)
        {
            return board[j];
        }
    }

    // Check diagonals
    if (board[0] == board[size - 1] && board[0] == board[size - 2] && board[0] != 0)
    {
        return board[0];
    }

    // No winner
    return -1;
}

void print_board(int *board, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d ", board[i]);
    }

    printf("\n");
}

int main()
{
    play_game(MAX_SIZE);

    return 0;
}