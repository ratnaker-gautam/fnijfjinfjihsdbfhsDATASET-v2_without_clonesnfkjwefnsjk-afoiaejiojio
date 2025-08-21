//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_board(int board[3][3]) {
    int i, j;
    for(i=0; i<3; i++) {
        for(j=0; j<3; j++) {
            if(board[i][j] == 1)
                printf("X ");
            else if(board[i][j] == 2)
                printf("O ");
            else
                printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_win(int board[3][3]) {
    int i;

    // check rows
    for(i=0; i<3; i++) {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
    }

    // check columns
    for(i=0; i<3; i++) {
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return 1;
    }

    // check diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;

    return 0;
}

void play_game(int board[3][3]) {
    int player = 1;
    int choice;
    int valid_move = 0;

    while(1) {
        system("clear");
        print_board(board);

        printf("\nPlayer %d's turn\n", player);
        valid_move = 0;

        while(!valid_move) {
            printf("Enter your move (1-9): ");
            scanf("%d", &choice);

            if(choice >= 1 && choice <= 9 && board[choice/3][choice%3] == 0) {
                board[choice/3][choice%3] = player;
                valid_move = 1;
            } else {
                printf("Invalid move. Try again.\n");
            }
        }

        if(check_win(board)) {
            printf("\nPlayer %d wins!\n", player);
            break;
        }

        player = (player == 1)? 2 : 1;
    }
}

int main() {
    int board[3][3] = {{0,0,0},{0,0,0},{0,0,0}};
    srand(time(NULL));
    int start_player = rand() % 2 + 1;

    while(1) {
        system("clear");
        printf("Welcome to Tic Tac Toe!\n");
        printf("Press enter to start...\n");
        getchar();

        play_game(board);

        printf("\nDo you want to play again? (y/n): ");
        char choice;
        scanf(" %c", &choice);

        if(choice!= 'y')
            break;

        int i, j;
        for(i=0; i<3; i++) {
            for(j=0; j<3; j++) {
                board[i][j] = 0;
            }
        }

        start_player = (start_player == 1)? 2 : 1;
    }

    return 0;
}