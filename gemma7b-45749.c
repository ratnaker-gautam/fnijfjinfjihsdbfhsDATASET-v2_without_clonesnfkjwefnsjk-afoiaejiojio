//Gemma-7B DATASET v1.0 Category: Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num_players = 2;
    int current_player = 0;
    char board[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};

    // Game loop
    while (!is_board_full(board) && current_player < num_players - 1)
    {
        // Get the player's move
        int move = get_player_move();

        // Place the move on the board
        board[move - 1] = current_player + 1;

        // Switch to the next player
        current_player = (current_player + 1) % num_players;
    }

    // Check if the game is won or ended in a draw
    if (is_game_won(board, current_player) || is_board_full(board))
    {
        // Print the winner or draw message
        print_winner(board, current_player);
    }

    return 0;
}

// Helper functions
int is_board_full(char *board)
{
    for (int i = 0; i < 9; i++)
    {
        if (board[i] == ' ')
            return 0;
    }

    return 1;
}

int is_game_won(char *board, int current_player)
{
    // Check rows
    for (int i = 0; i < 9; i++)
    {
        if (board[i] == current_player && board[i + 1] == current_player && board[i + 2] == current_player)
            return 1;
    }

    // Check columns
    for (int i = 0; i < 3; i++)
    {
        if (board[i] == current_player && board[i + 3] == current_player && board[i + 6] == current_player)
            return 1;
    }

    // Check diagonals
    if (board[0] == current_player && board[4] == current_player && board[8] == current_player)
        return 1;
    else if (board[2] == current_player && board[4] == current_player && board[6] == current_player)
        return 1;

    return 0;
}

void print_winner(char *board, int current_player)
{
    printf("Player %d won!", current_player);
    printf("\n");
    printf("The board was:");
    printf("\n");
    for (int i = 0; i < 9; i++)
    {
        printf("%c ", board[i]);
    }
    printf("\n");
}

int get_player_move()
{
    int move;

    printf("Enter your move (1-9): ");
    scanf("%d", &move);

    return move;
}