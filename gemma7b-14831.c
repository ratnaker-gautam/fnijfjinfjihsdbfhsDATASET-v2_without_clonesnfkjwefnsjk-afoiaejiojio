//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 6

int main()
{
    // Define board
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0},
                                  {0, 0, 0, 0, 0, 0}};

    // Place pieces
    board[1][2] = 1;
    board[1][3] = 1;
    board[2][4] = 2;
    board[2][5] = 2;

    // Game loop
    int game_over = 0;
    while (!game_over)
    {
        // Get player move
        int move_row, move_col;
        printf("Enter move (row, column): ");
        scanf("%d %d", &move_row, &move_col);

        // Validate move
        if (move_row < 0 || move_row >= BOARD_SIZE)
        {
            printf("Invalid move row.\n");
            continue;
        }
        if (move_col < 0 || move_col >= BOARD_SIZE)
        {
            printf("Invalid move column.\n");
            continue;
        }

        // Check if move is valid
        if (board[move_row][move_col] == 0)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Make move
        board[move_row][move_col] = -1;

        // Check if game is over
        game_over = check_game_over(board);

        // Print board
        print_board(board);
    }

    // End game
    printf("Game over!\n");

    return 0;
}

int check_game_over(int **board)
{
    // Check if any piece reaches the opposite side
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            if (board[r][c] == 1 && board[r][c] == board[BOARD_SIZE - 1][BOARD_SIZE - 1])
            {
                return 1;
            }
            else if (board[r][c] == 2 && board[r][c] == board[0][0])
            {
                return 1;
            }
        }
    }

    // If no piece reaches the opposite side, check if all pieces are captured
    for (int r = 0; r < BOARD_SIZE; r++)
    {
        for (int c = 0; c < BOARD_SIZE; c++)
        {
            if (board[r][c] != -1)
            {
                return 0;
            }
        }
    }

    // If no moves are valid, the game is over
    return 1;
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