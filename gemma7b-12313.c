//Gemma-7B DATASET v1.0 Category: Table Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[6][6] = {{0, 0, 0, 0, 0, 0},
                           {0, 1, 1, 1, 0, 0},
                           {0, 1, 0, 0, 1, 0},
                           {0, 1, 0, 1, 0, 0},
                           {0, 1, 0, 0, 1, 0},
                           {0, 0, 0, 0, 0, 0}};

    int move_count = 0;

    // Play until someone wins or there is a draw
    while (!check_win(board) && move_count < 6)
    {
        // Get the player's move
        int move = get_move(board);

        // Make the move
        make_move(board, move);

        // Increment the move count
        move_count++;
    }

    // Print the winner or draw message
    print_winner(board);
}

int check_win(int **board)
{
    // Check for a win in the rows
    for (int r = 0; r < 6; r++)
    {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] != 0)
        {
            return 1;
        }
    }

    // Check for a win in the columns
    for (int c = 0; c < 6; c++)
    {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] != 0)
        {
            return 1;
        }
    }

    // Check for a win in the diagonal
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != 0)
    {
        return 1;
    }

    // If there has not been a win, return 0
    return 0;
}

int get_move(int **board)
{
    // Get the player's move
    int move = -1;

    // Loop until the move is valid
    while (move < 0 || move >= 36)
    {
        printf("Enter your move (0-35): ");
        scanf("%d", &move);
    }

    // Return the move
    return move;
}

void make_move(int **board, int move)
{
    // Calculate the row and column of the move
    int row = move / 6;
    int col = move % 6;

    // Make the move
    board[row][col] = 1;
}

void print_winner(int **board)
{
    // Print the winner message
    printf("Winner: %d\n", board[0][0]);
}