//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: thoughtful
#include <stdlib.h>
#include <stdio.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2

#define EMPTY_SPACE 0

int main()
{
    // Define the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                 {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                 {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

    // Initialize the game state
    int game_state = 0;

    // Loop until the game is over
    while (game_state == 0)
    {
        // Get the player's move
        int move_x, move_y;
        printf("Enter your move (x, y): ");
        scanf("%d %d", &move_x, &move_y);

        // Validate the move
        if (move_x < 0 || move_x >= BOARD_SIZE || move_y < 0 || move_y >= BOARD_SIZE)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Check if the move is valid
        if (board[move_x][move_y] != EMPTY_SPACE)
        {
            printf("Move already made.\n");
            continue;
        }

        // Make the move
        board[move_x][move_y] = PLAYER_X;

        // Check if the player has won
        game_state = check_win(board, PLAYER_X);

        // If the player has not won, it is the opponent's turn
        if (game_state == 0)
        {
            // Make the opponent's move
            board[move_x][move_y] = PLAYER_O;

            // Check if the opponent has won
            game_state = check_win(board, PLAYER_O);
        }
    }

    // Print the game board
    print_board(board);

    // Print the game winner
    if (game_state == PLAYER_X)
    {
        printf("You won!");
    }
    else if (game_state == PLAYER_O)
    {
        printf("The computer won!");
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}

int check_win(int **board, int player)
{
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        if (board[r][0] == player && board[r][1] == player && board[r][2] == player)
        {
            return player;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++)
    {
        if (board[0][c] == player && board[1][c] == player && board[2][c] == player)
        {
            return player;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return player;
    }
    else if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
    {
        return player;
    }

    // No winner
    return 0;
}

void print_board(int **board)
{
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }
}