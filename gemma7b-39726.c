//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT 0
#define PLAYER_X 1
#define PLAYER_O 2

#define MOVE_INVALID -1
#define MOVE_WIN 1
#define MOVE_DRAW 2

int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                               {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                               {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

int main()
{
    int player = PLAYER_X;
    int move = MOVE_INVALID;
    int game_status = MOVE_DRAW;

    // Seed the random number generator
    srand(time(NULL));

    // Play the game until someone wins, draws, or makes an invalid move
    while (game_status == MOVE_INVALID)
    {
        // Get the player's move
        move = get_move(player);

        // Check if the move is valid
        if (move == MOVE_INVALID)
        {
            // Invalid move, so prompt the player to try again
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Make the move
        board[move / BOARD_SIZE][move % BOARD_SIZE] = player;

        // Check if the player has won
        if (check_win(player) == MOVE_WIN)
        {
            game_status = MOVE_WIN;
        }
        // Check if the board is full
        else if (board_is_full() == MOVE_DRAW)
        {
            game_status = MOVE_DRAW;
        }
    }

    // Print the game results
    print_board();
    printf("Game Over! The winner is: ");
    switch (game_status)
    {
        case MOVE_WIN:
            printf("Player %d\n", player);
            break;
        case MOVE_DRAW:
            printf("It's a draw\n");
            break;
    }

    return 0;
}

int get_move(int player)
{
    // Get a random move
    int move = rand() % 9;

    // Check if the move is valid
    while (board[move / BOARD_SIZE][move % BOARD_SIZE] != EMPTY_SPOT)
    {
        move = rand() % 9;
    }

    return move;
}

int check_win(int player)
{
    // Check if the player has won horizontally
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
        {
            return MOVE_WIN;
        }
    }

    // Check if the player has won vertically
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
        {
            return MOVE_WIN;
        }
    }

    // Check if the player has won diagonally
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return MOVE_WIN;
    }

    // If none of the above conditions are met, the player has not won
    return MOVE_INVALID;
}

int board_is_full()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == EMPTY_SPOT)
            {
                return MOVE_INVALID;
            }
        }
    }

    // If all spots are filled, the board is full
    return MOVE_DRAW;
}

void print_board()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }

        printf("\n");
    }
}