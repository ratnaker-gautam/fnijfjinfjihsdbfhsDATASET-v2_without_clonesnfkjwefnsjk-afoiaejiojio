//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

int main()
{
    int size = MAX_SIZE;
    int **arr = (int **)malloc(size * sizeof(int *));
    for (int i = 0; i < size; i++)
    {
        arr[i] = (int *)malloc(size * sizeof(int));
    }

    // Initialize the game board
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            arr[i][j] = 0;
        }
    }

    // Game loop
    int game_state = 1;
    while (game_state)
    {
        // Get the player's move
        int move_x, move_y;
        printf("Enter move (x, y): ");
        scanf("%d %d", &move_x, &move_y);

        // Check if the move is valid
        if (move_x < 0 || move_x >= size || move_y < 0 || move_y >= size)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Mark the move on the board
        arr[move_x][move_y] = 1;

        // Check if the player has won
        int winner = check_winner(arr, size);
        if (winner)
        {
            printf("You won!\n");
            game_state = 0;
        }
        else
        {
            // Draw the board
            draw_board(arr, size);

            // Check if the board is full
            if (is_board_full(arr, size))
            {
                printf("It's a draw.\n");
                game_state = 0;
            }
        }
    }

    // Free the memory
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            free(arr[i][j]);
        }
        free(arr[i]);
    }
    free(arr);

    return 0;
}

int check_winner(int **arr, int size)
{
    // Check rows
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size - 1; j++)
        {
            if (arr[i][j] == arr[i][j + 1] && arr[i][j] != 0)
            {
                return 1;
            }
        }
    }

    // Check columns
    for (int j = 0; j < size; j++)
    {
        for (int i = 0; i < size - 1; i++)
        {
            if (arr[i][j] == arr[i + 1][j] && arr[i][j] != 0)
            {
                return 1;
            }
        }
    }

    // Check diagonals
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - 1; j++)
        {
            if (arr[i][j] == arr[i + 1][j + 1] && arr[i][j] != 0)
            {
                return 1;
            }
        }
    }

    return 0;
}

void draw_board(int **arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

int is_board_full(int **arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            if (arr[i][j] == 0)
            {
                return 0;
            }
        }
    }

    return 1;
}