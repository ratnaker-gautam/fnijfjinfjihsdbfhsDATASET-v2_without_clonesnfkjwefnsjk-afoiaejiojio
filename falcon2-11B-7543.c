//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int score;
} Score;

int main() {
    Ball ball;
    Paddle player;
    Paddle ai;
    Score score;

    srand(time(NULL));

    player.x = 0;
    player.y = 0;
    ai.x = 15;
    ai.y = 0;
    ball.x = 7;
    ball.y = 0;
    ball.dx = 1;
    ball.dy = 1;
    score.score = 0;

    printf("Press Enter to start game\n");
    getchar();

    while (1) {
        printf("Score: %d\n", score.score);
        printf("Player paddle: (%d, %d)\n", player.x, player.y);
        printf("AI paddle: (%d, %d)\n", ai.x, ai.y);
        printf("Ball: (%d, %d)\n", ball.x, ball.y);
        printf("Press Enter to move paddle\n");
        getchar();

        if (ball.x == 0 || ball.x == 16) {
            ball.dx = -ball.dx;
        }
        if (ball.y == 0 || ball.y == 16) {
            ball.dy = -ball.dy;
        }
        if (ball.x + ball.dx < player.x + 1 && ball.x + ball.dx > player.x - 1) {
            if (ball.y < player.y + 1 && ball.y > player.y - 1) {
                ball.dy = -ball.dy;
            }
        }
        if (ball.x + ball.dx < ai.x + 1 && ball.x + ball.dx > ai.x - 1) {
            if (ball.y < ai.y + 1 && ball.y > ai.y - 1) {
                ball.dy = -ball.dy;
            }
        }
        if (ball.y + ball.dy < 0 || ball.y + ball.dy > 15) {
            ball.dy = -ball.dy;
        }
        if (ball.x + ball.dx < 0) {
            ball.dx = -ball.dx;
            score.score++;
        }
        if (ball.x + ball.dx > 15) {
            ball.dx = -ball.dx;
            score.score++;
        }
        if (ball.x + ball.dx < player.x + 1 && ball.x + ball.dx > player.x - 1) {
            if (ball.y < player.y + 1 && ball.y > player.y - 1) {
                ball.dx = -ball.dx;
                score.score++;
            }
        }
        if (ball.x + ball.dx < ai.x + 1 && ball.x + ball.dx > ai.x - 1) {
            if (ball.y < ai.y + 1 && ball.y > ai.y - 1) {
                ball.dx = -ball.dx;
                score.score++;
            }
        }
        printf("Player paddle: (%d, %d)\n", player.x, player.y);
        printf("AI paddle: (%d, %d)\n", ai.x, ai.y);
        printf("Ball: (%d, %d)\n", ball.x, ball.y);
        printf("Press Enter to move paddle\n");
        getchar();
    }
}