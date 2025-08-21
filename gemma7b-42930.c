//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main()
{
    int x, y, size, score = 0;
    char board[MAX_SIZE][MAX_SIZE] = { 0 };

    // Initialize the game board
    size = 5;
    for (x = 0; x < size; x++)
    {
        for (y = 0; y < size; y++)
        {
            board[x][y] = '-';
        }
    }

    // Place the initial piece
    board[2][2] = 'X';

    // Game loop
    while (1)
    {
        // Get the player's move
        printf("Enter move (x, y): ");
        scanf("%d %d", &x, &y);

        // Validate the move
        if (x < 0 || x >= size || y < 0 || y >= size)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Check if the move is valid
        if (board[x][y] != '-')
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the piece
        board[x][y] = 'X';

        // Check if the player has won
        if (check_win(board, size, x, y) == 1)
        {
            printf("You win!\n");
            break;
        }

        // Check if the board is full
        if (is_board_full(board, size) == 1)
        {
            printf("It's a draw.\n");
            break;
        }

        // Increment the score
        score++;

        // Display the board
        display_board(board, size);

        // Prompt the player to continue
        printf("Continue? (y/n): ");
        char continue_yn;
        scanf("%c", &continue_yn);

        // Check if the player wants to continue
        if (continue_yn != 'y')
        {
            break;
        }
    }

    // Display the final score
    printf("Your final score: %d\n", score);

    return 0;
}

int check_win(char **board, int size, int x, int y)
{
    // Check rows
    for (int i = 0; i < size; i++)
    {
        if (board[x][i] == board[x][y] && board[x][i] != '-')
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < size; j++)
    {
        if (board[j][y] == board[x][y] && board[j][y] != '-')
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[x - 1][y - 1] == board[x][y] && board[x - 1][y - 1] != '-')
    {
        return 1;
    }

    if (board[x + 1][y - 1] == board[x][y] && board[x + 1][y - 1] != '-')
    {
        return 1;
    }

    return 0;
}

int is_board_full(char **board, int size)
{
    for (int x = 0; x < size; x++)
    {
        for (int y = 0; y < size; y++)
        {
            if (board[x][y] == '-')
            {
                return 0;
            }
        }
    }

    return 1;
}

void display_board(char **board, int size)
{
    for (int x = 0; x < size; x++)
    {
        for (int y = 0; y < size; y++)
        {
            printf("%c ", board[x][y]);
        }

        printf("\n");
    }
}