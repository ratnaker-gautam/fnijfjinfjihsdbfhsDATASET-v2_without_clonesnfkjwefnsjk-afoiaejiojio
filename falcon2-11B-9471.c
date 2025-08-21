//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Initialize board
    int board[3][3] = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };

    // Create a player for the AI
    int ai_player = 2; // player 2 is AI

    // Create a player for the user
    int user_player = 1; // player 1 is user

    // Print board before the game starts
    printf("Before the game starts:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Main game loop
    while (1) {
        // Print board after each move
        printf("Current board:\n");
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Get user's move
        int row, col;
        printf("Player %d, enter row and column (1-3): ", user_player);
        scanf("%d%d", &row, &col);

        // Check if move is valid
        if (board[row-1][col-1] == 0) {
            // User made a valid move
            board[row-1][col-1] = user_player;

            // Check if user won
            if (board[0][0] == board[0][1] && board[0][1] == board[0][2] && board[0][2] == user_player) {
                printf("Player %d won!\n", user_player);
                break;
            } else if (board[1][0] == board[1][1] && board[1][1] == board[1][2] && board[1][2] == user_player) {
                printf("Player %d won!\n", user_player);
                break;
            } else if (board[2][0] == board[2][1] && board[2][1] == board[2][2] && board[2][2] == user_player) {
                printf("Player %d won!\n", user_player);
                break;
            } else if (board[0][0] == board[1][0] && board[1][0] == board[2][0] && board[2][0] == user_player) {
                printf("Player %d won!\n", user_player);
                break;
            } else if (board[0][1] == board[1][1] && board[1][1] == board[2][1] && board[2][1] == user_player) {
                printf("Player %d won!\n", user_player);
                break;
            } else if (board[0][2] == board[1][2] && board[1][2] == board[2][2] && board[2][2] == user_player) {
                printf("Player %d won!\n", user_player);
                break;
            } else if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2] == user_player) {
                printf("Player %d won!\n", user_player);
                break;
            } else if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[2][0] == user_player) {
                printf("Player %d won!\n", user_player);
                break;
            }

            // AI's turn
            ai_player =!ai_player; // Switch AI player

            // Check if AI made a valid move
            int ai_row, ai_col;
            printf("AI player %d, enter row and column (1-3): ", ai_player);
            scanf("%d%d", &ai_row, &ai_col);

            // Check if AI won
            if (board[0][0] == board[0][1] && board[0][1] == board[0][2] && board[0][2] == ai_player) {
                printf("AI won!\n");
                break;
            } else if (board[1][0] == board[1][1] && board[1][1] == board[1][2] && board[1][2] == ai_player) {
                printf("AI won!\n");
                break;
            } else if (board[2][0] == board[2][1] && board[2][1] == board[2][2] && board[2][2] == ai_player) {
                printf("AI won!\n");
                break;
            } else if (board[0][0] == board[1][0] && board[1][0] == board[2][0] && board[2][0] == ai_player) {
                printf("AI won!\n");
                break;
            } else if (board[0][1] == board[1][1] && board[1][1] == board[2][1] && board[2][1] == ai_player) {
                printf("AI won!\n");
                break;
            } else if (board[0][2] == board[1][2] && board[1][2] == board[2][2] && board[2][2] == ai_player) {
                printf("AI won!\n");
                break;
            } else if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2] == ai_player) {
                printf("AI won!\n");
                break;
            } else if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[2][0] == ai_player) {
                printf("AI won!\n");
                break;
            }
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}