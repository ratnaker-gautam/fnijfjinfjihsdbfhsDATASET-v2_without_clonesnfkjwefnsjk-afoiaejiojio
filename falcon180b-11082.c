//Falcon-180B DATASET v1.0 Category: Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MIN_VALUE 1
#define MAX_VALUE 100

int main() {
    int board[SIZE][SIZE] = {0};
    int player_score = 0, computer_score = 0;
    int player_move, computer_move;
    int game_over = 0;
    char play_again;

    srand(time(0));

    do {
        system("clear");
        printf("Player 1 score: %d\n", player_score);
        printf("Player 2 score: %d\n", computer_score);
        printf("\n");
        for(int i=0; i<SIZE; i++) {
            for(int j=0; j<SIZE; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        printf("\nPlayer 1's turn. Enter your move (1-%d): ", SIZE-1);
        scanf("%d", &player_move);

        if(player_move < MIN_VALUE || player_move > MAX_VALUE || board[player_move-1][0]!= 0) {
            printf("Invalid move. Computer gets a point.\n");
            computer_score++;
        } else {
            board[player_move-1][0] = 1;
            player_score++;
        }

        computer_move = rand() % SIZE;
        while(computer_move == player_move || board[computer_move][0]!= 0) {
            computer_move = rand() % SIZE;
        }
        board[computer_move][0] = 2;

        if(player_score == SIZE*SIZE) {
            printf("\nPlayer 1 wins!\n");
            game_over = 1;
        } else if(computer_score == SIZE*SIZE) {
            printf("\nPlayer 2 wins!\n");
            game_over = 1;
        }

        if(game_over) {
            printf("\nDo you want to play again? (y/n): ");
            scanf(" %c", &play_again);
            if(play_again == 'y' || play_again == 'Y') {
                system("clear");
                for(int i=0; i<SIZE; i++) {
                    for(int j=0; j<SIZE; j++) {
                        board[i][j] = 0;
                    }
                }
                player_score = 0;
                computer_score = 0;
                game_over = 0;
            }
        }

    } while(game_over == 0);

    return 0;
}