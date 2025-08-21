//Gemma-7B DATASET v1.0 Category: Table Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 10

int main()
{
    int board[MAX_NUM][MAX_NUM] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int player1_move, player2_move;
    int game_over = 0;

    printf("Welcome to C Table Game!\n");
    printf("------------------------\n");

    // Game loop
    while (!game_over)
    {
        // Get player 1's move
        printf("Enter your move (e.g. 1,2): ");
        scanf("%d", &player1_move);

        // Get player 2's move
        printf("Enter your move (e.g. 3,4): ");
        scanf("%d", &player2_move);

        // Check if move is valid
        if (board[player1_move][player2_move] != 0)
        {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Place pieces on the board
        board[player1_move][player2_move] = 1;

        // Check if game is over
        game_over = check_game_over(board);

        // Print the board
        print_board(board);
    }

    // Game over message
    printf("Game over! The winner is...");

    return 0;
}

int check_game_over(int **board)
{
    // Check rows
    for (int i = 0; i < MAX_NUM; i++)
    {
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] == 1)
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < MAX_NUM; j++)
    {
        if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] == 1)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == 1)
    {
        return 1;
    }

    // If all moves have been made and there is no winner, the game is over
    return 0;
}

void print_board(int **board)
{
    for (int i = 0; i < MAX_NUM; i++)
    {
        for (int j = 0; j < MAX_NUM; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}