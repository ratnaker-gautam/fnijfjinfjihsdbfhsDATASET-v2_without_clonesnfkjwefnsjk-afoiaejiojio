//Gemma-7B DATASET v1.0 Category: Table Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0}};

    int player_1_pieces = 5;
    int player_2_pieces = 5;

    // Place the pieces on the board
    place_pieces(board, player_1_pieces, player_2_pieces);

    // Play the game
    play_game(board);

    // Print the final board
    print_board(board);

    return 0;
}

void place_pieces(int **board, int player_1_pieces, int player_2_pieces)
{
    // Place the player_1_pieces on the board
    for (int i = 0; i < player_1_pieces; i++)
    {
        board[0][i] = 1;
    }

    // Place the player_2_pieces on the board
    for (int i = 0; i < player_2_pieces; i++)
    {
        board[BOARD_SIZE - 1][i] = 2;
    }
}

void play_game(int **board)
{
    // The game loop
    while (!game_over(board))
    {
        // Get the player's move
        int move = get_move(board);

        // Make the move
        make_move(board, move);
    }
}

void print_board(int **board)
{
    // Print the board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int game_over(int **board)
{
    // Check if the player_1 has won
    if (check_win(board, 1) == 1)
    {
        return 1;
    }

    // Check if the player_2 has won
    if (check_win(board, 2) == 1)
    {
        return 1;
    }

    // If there are no more moves, the game is a draw
    return 0;
}

int get_move(int **board)
{
    // Get the player's move
    int move = rand() % BOARD_SIZE;

    // If the move is invalid, get another move
    while (!valid_move(board, move))
    {
        move = rand() % BOARD_SIZE;
    }

    return move;
}

void make_move(int **board, int move)
{
    // Make the move
    board[move][0] = 1;
}

int check_win(int **board, int player)
{
    // Check if the player has won horizontally
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player && board[i][3] == player && board[i][4] == player)
        {
            return 1;
        }
    }

    // Check if the player has won vertically
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player && board[3][j] == player && board[4][j] == player)
        {
            return 1;
        }
    }

    // Check if the player has won diagonally
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player && board[3][3] == player && board[4][4] == player)
    {
        return 1;
    }

    // If the player has not won, return 0
    return 0;
}

int valid_move(int **board, int move)
{
    // If the move is out of bounds, return 0
    if (move < 0 || move >= BOARD_SIZE)
    {
        return 0;
    }

    // If the move is already taken, return 0
    if (board[move][0] != 0)
    {
        return 0;
    }

    // If the move is valid, return 1
    return 1;
}