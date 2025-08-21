//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[10][10];
    int ball[2];
    int player1score = 0;
    int player2score = 0;

    srand(time(0));

    printf("Welcome to Pong!n");
    printf("Player 1: 'w' to move left,'s' to move rightn");
    printf("Player 2: 'Up' to move left, 'Down' to move rightn");
    printf("To start the game, press any key...\n");
    getchar();

    while (1) {
        if (rand() % 2 == 0) {
            ball[0] = rand() % 10;
            ball[1] = rand() % 10;
        } else {
            ball[0] = rand() % 10;
            ball[1] = rand() % 10;
            board[ball[0]][ball[1]] = 1;
        }

        printf("Ball: %d %d\n", ball[0], ball[1]);
        printf("Board:n");
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (board[i][j] == 1) {
                    printf(" *");
                } else {
                    printf(". ");
                }
            }
            printf("\n");
        }

        printf("\nPlayer 1: %d\nPlayer 2: %d\n", player1score, player2score);

        if (board[ball[0]][ball[1]]!= 0) {
            if (ball[0] == 0 && ball[1] == 9) {
                player1score++;
            } else if (ball[0] == 9 && ball[1] == 0) {
                player2score++;
            }
        }

        if (board[ball[0]][ball[1]]!= 0) {
            board[ball[0]][ball[1]] = 1;
            if (ball[0] == 0 && ball[1] == 9) {
                board[0][9] = 1;
            } else if (ball[0] == 9 && ball[1] == 0) {
                board[9][0] = 1;
            }
        }

        if (board[ball[0]][ball[1]] == 0) {
            ball[0] = 0;
            ball[1] = 9;
        }

        int direction = 0;
        if (rand() % 2 == 0) {
            direction = 1;
        }

        if (direction) {
            if (ball[0] == 0 && ball[1] == 9) {
                ball[0] = 9;
                ball[1] = 0;
            } else if (ball[0] == 9 && ball[1] == 0) {
                ball[0] = 0;
                ball[1] = 9;
            }
        }

        if (ball[0] == 0 || ball[0] == 9 || ball[1] == 0 || ball[1] == 9) {
            if (ball[0] == 0 && ball[1] == 9) {
                player1score++;
            } else if (ball[0] == 9 && ball[1] == 0) {
                player2score++;
            }
            ball[0] = rand() % 10;
            ball[1] = rand() % 10;
        }

        if (board[ball[0]][ball[1]] == 1) {
            if (ball[0] == 0 && ball[1] == 9) {
                player1score++;
            } else if (ball[0] == 9 && ball[1] == 0) {
                player2score++;
            }
        }

        if (player1score == 10) {
            printf("Player 1 wins!\n");
            break;
        } else if (player2score == 10) {
            printf("Player 2 wins!\n");
            break;
        }

        if (getchar()!= '\n') {
            break;
        }
    }

    return 0;
}