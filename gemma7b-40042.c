//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'

int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                              {0, 0, 0},
                              {0, 0, 0}};

char get_move(int player)
{
    char move;

    printf("Enter your move (e.g. a1, b2, c3): ");
    scanf("%c", &move);

    return move;
}

void place_move(char move, int player)
{
    switch (move)
    {
        case 'a1':
            board[0][0] = player;
            break;
        case 'b2':
            board[1][1] = player;
            break;
        case 'c3':
            board[2][2] = player;
            break;
        default:
            printf("Invalid move.\n");
            break;
    }
}

int check_win(int player)
{
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++)
    {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] == player)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player)
    {
        return 1;
    }

    // If all moves have been made and there is no winner, it's a draw
    return 0;
}

int main()
{
    char current_player = PLAYER_X;

    // Initialize the board
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            board[r][c] = 0;
        }
    }

    // Play the game
    while (!check_win(current_player) && board[2][2] != 0)
    {
        char move = get_move(current_player);
        place_move(move, current_player);

        current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    // Check if there has been a winner or a draw
    if (check_win(current_player) == 1)
    {
        printf("Congratulations! You win!");
    }
    else if (board[2][2] == 0)
    {
        printf("It's a draw.");
    }

    return 0;
}