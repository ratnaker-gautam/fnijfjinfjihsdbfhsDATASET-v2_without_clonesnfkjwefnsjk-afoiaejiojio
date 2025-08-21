//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));
    int board[8][8] = {
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0}
    };
    int moves[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int player = 1;
    int opp_player = -1;
    int turn = 0;
    int winner = 0;
    int game_over = 0;
    int last_move = -1;
    
    while (game_over == 0) {
        printf("It's %d's turn.\n", player);
        printf("Current board:\n");
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
        printf("\n");
        
        int x = rand() % 8;
        int y = rand() % 8;
        if (moves[x]!= 1 && moves[y]!= 1) {
            board[x][y] = player;
            moves[x] = 1;
            moves[y] = 1;
            last_move = 1;
        }
        
        printf("Player %d made a move: (%d, %d).\n", player, x, y);
        printf("Current board:\n");
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
        printf("\n");
        
        if (board[0][0] == board[0][0] && board[0][0]!= 0) {
            winner = board[0][0];
            game_over = 1;
        }
        else if (board[0][7] == board[0][7] && board[0][7]!= 0) {
            winner = board[0][7];
            game_over = 1;
        }
        else if (board[7][0] == board[7][0] && board[7][0]!= 0) {
            winner = board[7][0];
            game_over = 1;
        }
        else if (board[7][7] == board[7][7] && board[7][7]!= 0) {
            winner = board[7][7];
            game_over = 1;
        }
        else if (board[0][1] == board[0][1] && board[0][1]!= 0) {
            winner = board[0][1];
            game_over = 1;
        }
        else if (board[0][6] == board[0][6] && board[0][6]!= 0) {
            winner = board[0][6];
            game_over = 1;
        }
        else if (board[7][1] == board[7][1] && board[7][1]!= 0) {
            winner = board[7][1];
            game_over = 1;
        }
        else if (board[7][6] == board[7][6] && board[7][6]!= 0) {
            winner = board[7][6];
            game_over = 1;
        }
        else if (board[1][0] == board[1][0] && board[1][0]!= 0) {
            winner = board[1][0];
            game_over = 1;
        }
        else if (board[1][7] == board[1][7] && board[1][7]!= 0) {
            winner = board[1][7];
            game_over = 1;
        }
        else if (board[6][0] == board[6][0] && board[6][0]!= 0) {
            winner = board[6][0];
            game_over = 1;
        }
        else if (board[6][7] == board[6][7] && board[6][7]!= 0) {
            winner = board[6][7];
            game_over = 1;
        }
        else if (board[0][2] == board[0][2] && board[0][2]!= 0) {
            winner = board[0][2];
            game_over = 1;
        }
        else if (board[0][5] == board[0][5] && board[0][5]!= 0) {
            winner = board[0][5];
            game_over = 1;
        }
        else if (board[7][2] == board[7][2] && board[7][2]!= 0) {
            winner = board[7][2];
            game_over = 1;
        }
        else if (board[7][5] == board[7][5] && board[7][5]!= 0) {
            winner = board[7][5];
            game_over = 1;
        }
        else if (board[2][0] == board[2][0] && board[2][0]!= 0) {
            winner = board[2][0];
            game_over = 1;
        }
        else if (board[2][7] == board[2][7] && board[2][7]!= 0) {
            winner = board[2][7];
            game_over = 1;
        }
        else if (board[5][0] == board[5][0] && board[5][0]!= 0) {
            winner = board[5][0];
            game_over = 1;
        }
        else if (board[5][7] == board[5][7] && board[5][7]!= 0) {
            winner = board[5][7];
            game_over = 1;
        }
        else if (board[2][3] == board[2][3] && board[2][3]!= 0) {
            winner = board[2][3];
            game_over = 1;
        }
        else if (board[2][4] == board[2][4] && board[2][4]!= 0) {
            winner = board[2][4];
            game_over = 1;
        }
        else if (board[2][5] == board[2][5] && board[2][5]!= 0) {
            winner = board[2][5];
            game_over = 1;
        }
        else if (board[2][6] == board[2][6] && board[2][6]!= 0) {
            winner = board[2][6];
            game_over = 1;
        }
        else if (board[4][3] == board[4][3] && board[4][3]!= 0) {
            winner = board[4][3];
            game_over = 1;
        }
        else if (board[4][4] == board[4][4] && board[4][4]!= 0) {
            winner = board[4][4];
            game_over = 1;
        }
        else if (board[4][5] == board[4][5] && board[4][5]!= 0) {
            winner = board[4][5];
            game_over = 1;
        }
        else if (board[4][6] == board[4][6] && board[4][6]!= 0) {
            winner = board[4][6];
            game_over = 1;
        }
        else if (board[6][3] == board[6][3] && board[6][3]!= 0) {
            winner = board[6][3];
            game_over = 1;
        }
        else if (board[6][4] == board[6][4] && board[6][4]!= 0) {
            winner = board[6][4];
            game_over = 1;
        }
        else if (board[6][5] == board[6][5] && board[6][5]!= 0) {
            winner = board[6][5];
            game_over = 1;
        }
        else if (board[6][6] == board[6][6] && board[6][6]!= 0) {
            winner = board[6][6];
            game_over = 1;
        }
        
        if (game_over == 0) {
            if (player == 1) {
                player = -1;
            }
            else {
                player = 1;
            }
        }
        
        if (last_move == 1) {
            last_move = 0;
        }
        else {
            last_move = 1;
        }
    }
    
    return 0;
}