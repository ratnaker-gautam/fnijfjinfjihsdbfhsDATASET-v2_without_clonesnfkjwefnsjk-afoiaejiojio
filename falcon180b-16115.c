//Falcon-180B DATASET v1.0 Category: Educational ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 50

int main() {
    int board[SIZE][SIZE] = {0};
    int player_x = 0, player_y = 0, player_score = 0, computer_score = 0;
    int moves = 0;
    char mark = 'X';
    srand(time(0));

    printf("Welcome to Tic Tac Toe!\n");
    printf("You will play against the computer.\n");
    printf("Player %c, make your move:\n", mark);

    while(1) {
        system("clear");
        for(int i=0; i<SIZE; i++) {
            for(int j=0; j<SIZE; j++) {
                if(board[i][j] == 1)
                    printf(" %c ", mark);
                else if(board[i][j] == 2)
                    printf(" O ");
                else
                    printf(" %d ", board[i][j]);
            }
            printf("\n");
        }

        int x = rand() % SIZE, y = rand() % SIZE;
        if(board[x][y] == 0) {
            board[x][y] = mark;
            player_score++;
            moves++;
            printf("%d moves played.\n", moves);
            printf("Your score: %d\n", player_score);
            printf("Computer's score: %d\n", computer_score);
            system("sleep 1");

            if(player_score == SIZE*SIZE) {
                printf("Congratulations, you won!\n");
                break;
            }

            mark = (mark == 'X')? 'O' : 'X';
            computer_score = 0;
        }
        else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}