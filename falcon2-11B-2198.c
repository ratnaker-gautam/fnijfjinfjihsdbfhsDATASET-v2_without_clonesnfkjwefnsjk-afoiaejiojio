//Falcon2-11B DATASET v1.0 Category: Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
    int score;
} Player;

typedef struct {
    int x;
    int y;
    int score;
} Ball;

Player player1;
Player player2;
Ball ball;

int main() {
    srand(time(0));
    player1.x = 0;
    player1.y = 0;
    player2.x = 100;
    player2.y = 100;
    ball.x = 50;
    ball.y = 50;
    ball.score = 0;

    while (1) {
        printf("Player 1: (%d, %d) - %d\n", player1.x, player1.y, player1.score);
        printf("Player 2: (%d, %d) - %d\n", player2.x, player2.y, player2.score);
        printf("Ball: (%d, %d) - %d\n", ball.x, ball.y, ball.score);

        int dx = 0;
        int dy = 0;

        if (player1.x < ball.x)
            dx = 1;
        else if (player1.x > ball.x)
            dx = -1;

        if (player1.y < ball.y)
            dy = 1;
        else if (player1.y > ball.y)
            dy = -1;

        if (dx!= 0 || dy!= 0) {
            ball.x += dx;
            ball.y += dy;
            ball.score++;
        }

        if (ball.score == 10) {
            printf("Player 2 wins!\n");
            break;
        }

        if (ball.x < 0 || ball.x > 200 || ball.y < 0 || ball.y > 200) {
            printf("Game over!\n");
            break;
        }
    }

    return 0;
}