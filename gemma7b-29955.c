//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_CHAR ' '
#define PLAYER_CHAR 'X'
#define COMPUTER_CHAR 'O'

int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR},
                              {EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR},
                              {EMPTY_CHAR, EMPTY_CHAR, EMPTY_CHAR}};

int main()
{
    int playerTurn = 1;
    int gameWon = 0;
    char move;

    // Initialize the board
    initializeBoard();

    // Play the game
    while (!gameWon && move != 'q')
    {
        // Get the player's move
        getMove(&move);

        // Place the player's move
        placeMove(move);

        // Check if the player has won
        gameWon = checkWin();

        // Switch turns
        playerTurn = (playerTurn == 1) ? 2 : 1;
    }

    // Print the final board
    printBoard();

    return 0;
}

void initializeBoard()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = EMPTY_CHAR;
        }
    }
}

void getMove(char *move)
{
    printf("Enter your move (e.g. a1, b2, c3, q): ");
    scanf("%s", move);
}

void placeMove(char move)
{
    switch (move)
    {
        case 'a1':
            board[0][0] = PLAYER_CHAR;
            break;
        case 'b1':
            board[0][1] = PLAYER_CHAR;
            break;
        case 'c1':
            board[0][2] = PLAYER_CHAR;
            break;
        case 'a2':
            board[1][0] = PLAYER_CHAR;
            break;
        case 'b2':
            board[1][1] = PLAYER_CHAR;
            break;
        case 'c2':
            board[1][2] = PLAYER_CHAR;
            break;
        case 'a3':
            board[2][0] = PLAYER_CHAR;
            break;
        case 'b3':
            board[2][1] = PLAYER_CHAR;
            break;
        case 'c3':
            board[2][2] = PLAYER_CHAR;
            break;
        case 'q':
            printf("Thank you for playing!\n");
            exit(0);
            break;
        default:
            printf("Invalid move.\n");
            break;
    }
}

int checkWin()
{
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != EMPTY_CHAR)
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] != EMPTY_CHAR)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != EMPTY_CHAR)
    {
        return 1;
    }

    // If all cells are occupied and there is no winner, it's a draw
    return 0;
}

void printBoard()
{
    printf("   |   |   |\n");
    printf("--|---|---|--\n");
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%c | ", board[i][j]);
        }
        printf("\n");
    }
    printf("   |   |   |\n");
    printf("--|---|---|--\n");
}