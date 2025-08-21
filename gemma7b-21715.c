//Gemma-7B DATASET v1.0 Category: Table Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

void play_game()
{
    int board[6][6] = {{0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0, 0}};

    int player_1_color = 1;
    int player_2_color = 2;

    // Place the pieces
    board[2][2] = player_1_color;
    board[3][2] = player_2_color;

    // The game loop
    while (!game_over(board))
    {
        // Get the move
        int move = get_move();

        // Make the move
        make_move(board, move, player_1_color, player_2_color);

        // Print the board
        print_board(board);
    }

    // Print the winner
    print_winner(board);
}

int game_over(int **board)
{
    // Check if the player has won
    for (int i = 0; i < 6; i++)
    {
        if (board[i][0] == board[i][1] && board[i][0] == board[i][2] && board[i][0] != 0)
        {
            return 1;
        }
    }

    // Check if the player has won horizontally
    for (int j = 0; j < 6; j++)
    {
        if (board[0][j] == board[1][j] && board[0][j] == board[2][j] && board[0][j] != 0)
        {
            return 1;
        }
    }

    // Check if the player has won diagonally
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (board[i][j] == board[i-1][j-1] && board[i][j] == board[i-2][j-2] && board[i][j] != 0)
            {
                return 1;
            }
        }
    }

    // If there are no winner, the game is over
    return 0;
}

int get_move()
{
    // Get the move from the player
    int move = 0;

    // Validate the move
    while (move < 0 || move > 35)
    {
        printf("Enter your move (0-35): ");
        scanf("%d", &move);
    }

    return move;
}

void make_move(int **board, int move, int player_1_color, int player_2_color)
{
    // Make the move
    board[move/6][move%6] = player_1_color;

    // If the move was made by the first player, the second player must make their move
    if (player_1_color == player_1_color)
    {
        make_move(board, get_move(), player_2_color, player_1_color);
    }
}

void print_board(int **board)
{
    // Print the board
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void print_winner(int **board)
{
    // Print the winner
    if (board[0][0] == board[1][0] && board[0][0] == board[2][0] && board[0][0] != 0)
    {
        printf("Winner: Player 1\n");
    }
    else if (board[0][5] == board[1][5] && board[0][5] == board[2][5] && board[0][5] != 0)
    {
        printf("Winner: Player 1\n");
    }
    else if (board[5][0] == board[5][1] && board[5][0] == board[5][2] && board[5][0] != 0)
    {
        printf("Winner: Player 1\n");
    }
    else if (board[0][0] == board[3][0] && board[0][0] == board[6][0] && board[0][0] != 0)
    {
        printf("Winner: Player 1\n");
    }
    else if (board[0][5] == board[3][5] && board[0][5] == board[6][5] && board[0][5] != 0)
    {
        printf("Winner: Player 1\n");
    }
    else if (board[5][0] == board[3][0] && board[5][0] == board[6][0] && board[5][0] != 0)
    {
        printf("Winner: Player 1\n");
    }
    else if (board[0][0] == board[2][2] && board[0][0] == board[4][4] && board[0][0] != 0)
    {
        printf("Winner: Player 1\n");
    }
    else if (board[0][5] == board[2][2] && board[0][5] == board[4][4] && board[0][5] != 0)
    {
        printf("Winner: Player 1\n");
    }
    else if (board[5][0] == board[2][2] && board[5][0] == board[4][4] && board[5][0] != 0)
    {
        printf("Winner: Player 1\n");
    }
    else
    {
        printf("It's a draw\n");
    }
}

int main()
{
    play_game();

    return 0;
}