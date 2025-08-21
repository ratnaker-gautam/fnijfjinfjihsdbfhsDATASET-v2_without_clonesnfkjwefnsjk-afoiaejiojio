//Gemma-7B DATASET v1.0 Category: Table Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Initialize the game board
    char board[6][6] = {
        { ' ', ' ', ' ', ' ', ' ', ' ' },
        { ' ', 'O', 'O', ' ', ' ', ' ' },
        { ' ', 'O', ' ', 'O', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ' },
        { ' ', ' ', 'O', ' ', ' ', ' ' },
        { ' ', ' ', ' ', ' ', ' ', ' ' }
    };

    // Place the first O
    board[2][2] = 'O';

    // Game loop
    int game_over = 0;
    while (!game_over)
    {
        // Get the player's move
        int row, col;
        printf("Enter row (1-5): ");
        scanf("%d", &row);
        printf("Enter column (1-5): ");
        scanf("%d", &col);

        // Check if the move is valid
        if (board[row][col] != ' ')
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the player's O
        board[row][col] = 'O';

        // Check if the player has won
        game_over = check_win(board, row, col);

        // If the game is not over, print the board
        print_board(board);
    }

    // Print the game results
    printf("Game over!\n");
    print_board(board);

    return 0;
}

int check_win(char **board, int row, int col)
{
    // Check rows
    for (int i = 0; i < 6; i++)
    {
        if (board[row][i] == board[row][col] && board[row][i] == 'O')
        {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < 6; i++)
    {
        if (board[i][col] == board[row][col] && board[i][col] == 'O')
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[row - 1][col - 1] == board[row][col] && board[row - 1][col - 1] == 'O')
    {
        return 1;
    }

    if (board[row + 1][col + 1] == board[row][col] && board[row + 1][col + 1] == 'O')
    {
        return 1;
    }

    // If no win, return 0
    return 0;
}

void print_board(char **board)
{
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}