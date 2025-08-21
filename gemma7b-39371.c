//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: immersive
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2

#define MOVE_LEFT 0
#define MOVE_RIGHT 1
#define MOVE_UP 2
#define MOVE_DOWN 3

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                {0, 0, 0},
                                {0, 0, 0}};

    // Initialize the player's move
    int player_move = rand() % 2;

    // Game loop
    while (!board[player_move][player_move])
    {
        // Get the player's move
        player_move = rand() % 2;

        // Make the move
        board[player_move][player_move] = PLAYER_X;

        // Check if the player has won
        if (check_win(board, PLAYER_X))
        {
            printf("You win!");
            break;
        }

        // If the board is full, it's a draw
        else if (board[0][0] == BOARD_SIZE * BOARD_SIZE)
        {
            printf("Draw!");
            break;
        }

        // Next player's turn
        player_move = (player_move == 0) ? 1 : 0;
    }

    // Print the game board
    print_board(board);

    return 0;
}

int check_win(int **board, int player)
{
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        if (board[r][0] == player && board[r][1] == player && board[r][2] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++)
    {
        if (board[0][c] == player && board[1][c] == player && board[2][c] == player)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return 1;
    }

    // No win, so return 0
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