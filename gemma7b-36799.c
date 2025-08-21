//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 64

#define RED 1
#define BLACK 2

int main()
{
    int board[BOARD_SIZE] = {0};
    int turn = RED;
    int game_on = 1;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        board[i] = -1;
    }

    // Place the pieces
    board[12] = board[13] = board[14] = board[15] = RED;
    board[52] = board[53] = board[54] = board[55] = BLACK;

    // Play the game
    while (game_on)
    {
        // Get the move
        int move = get_move(turn);

        // Validate the move
        if (!valid_move(board, move, turn))
        {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move
        board[move] = turn;

        // Check if the game is over
        if (check_win(board, turn))
        {
            game_on = 0;
            printf("Congratulations! %d won!\n", turn);
        }

        // Switch turns
        turn = (turn == RED) ? BLACK : RED;
    }

    return 0;
}

// Get the move from the user
int get_move(int turn)
{
    int move;

    printf("Enter your move (e.g. 12-14): ");
    scanf("%d", &move);

    return move;
}

// Validate the move
int valid_move(int board[], int move, int turn)
{
    // Check if the move is within the board size
    if (move < 0 || move >= BOARD_SIZE)
    {
        return 0;
    }

    // Check if the move is occupied by the opposite color
    if (board[move] != -1 && board[move] != turn)
    {
        return 0;
    }

    // Check if the move is a capture
    if (board[move] != -1 && board[move] == turn)
    {
        return 0;
    }

    return 1;
}

// Check if the player has won
int check_win(int board[], int turn)
{
    // Check for a win in a row
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i] == turn && board[i+1] == turn && board[i+2] == turn)
        {
            return 1;
        }
    }

    // Check for a win in a column
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i] == turn && board[i+BOARD_SIZE] == turn && board[i+2*BOARD_SIZE] == turn)
        {
            return 1;
        }
    }

    // Check for a win in a diagonal
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i] == turn && board[i+BOARD_SIZE] == turn && board[i+2*BOARD_SIZE] == turn)
        {
            return 1;
        }
    }

    // No win
    return 0;
}