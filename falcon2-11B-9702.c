//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
    int score;
} AI;

int main() {
    srand(time(NULL));

    Paddle paddle1 = {20, 200};
    Paddle paddle2 = {680, 200};
    Ball ball = {300, 200};

    Player player1 = {20, 20};
    Player player2 = {680, 20};

    AI ai = {300, 200, 0};

    int score1 = 0;
    int score2 = 0;

    while (ball.x >= 0 && ball.x <= 680 && ball.y >= 0 && ball.y <= 200) {
        // Move the ball
        ball.x += 2;
        ball.y += 2;

        // Check if the ball hits the top or bottom wall
        if (ball.y <= 0 || ball.y >= 200) {
            ball.y = 200 - (ball.y - 0);
            ball.x += 4;
        }

        // Check if the ball hits the left or right wall
        if (ball.x <= 0 || ball.x >= 680) {
            ball.x = 680 - (ball.x - 0);
            ball.y += 4;
        }

        // Check if the ball hits the paddle
        if (ball.x >= paddle1.x && ball.x <= paddle1.x + 20 && ball.y >= paddle1.y && ball.y <= paddle1.y + 20) {
            ball.x += 4;
            ball.y += 4;
            score1++;
        } else if (ball.x >= paddle2.x && ball.x <= paddle2.x + 20 && ball.y >= paddle2.y && ball.y <= paddle2.y + 20) {
            ball.x += 4;
            ball.y += 4;
            score2++;
        }

        // Move the paddles
        if (paddle1.x >= 0 && paddle1.x <= 680 && paddle1.y >= 0 && paddle1.y <= 200) {
            if (player1.x > paddle1.x) {
                paddle1.x -= 10;
            } else if (player1.x < paddle1.x) {
                paddle1.x += 10;
            }
        }
        if (paddle2.x >= 0 && paddle2.x <= 680 && paddle2.y >= 0 && paddle2.y <= 200) {
            if (player2.x > paddle2.x) {
                paddle2.x -= 10;
            } else if (player2.x < paddle2.x) {
                paddle2.x += 10;
            }
        }

        // Move the players
        if (player1.x >= 0 && player1.x <= 680 && player1.y >= 0 && player1.y <= 200) {
            if (player1.x > paddle1.x) {
                player1.x -= 5;
            } else if (player1.x < paddle1.x) {
                player1.x += 5;
            }
        }
        if (player2.x >= 0 && player2.x <= 680 && player2.y >= 0 && player2.y <= 200) {
            if (player2.x > paddle2.x) {
                player2.x -= 5;
            } else if (player2.x < paddle2.x) {
                player2.x += 5;
            }
        }

        // Check if the ball hits the player
        if (ball.x >= player1.x && ball.x <= player1.x + 20 && ball.y >= player1.y && ball.y <= player1.y + 20) {
            score1--;
        } else if (ball.x >= player2.x && ball.x <= player2.x + 20 && ball.y >= player2.y && ball.y <= player2.y + 20) {
            score2--;
        }

        // Check if the player hits the AI
        if (player1.x >= ai.x && player1.x <= ai.x + 20 && player1.y >= ai.y && player1.y <= ai.y + 20) {
            ai.score++;
        } else if (player2.x >= ai.x && player2.x <= ai.x + 20 && player2.y >= ai.y && player2.y <= ai.y + 20) {
            ai.score++;
        }

        // Check if the AI wins
        if (ai.score == 21) {
            printf("AI wins!\n");
            break;
        }

        // Check if the player wins
        if (score1 == 21) {
            printf("Player 1 wins!\n");
            break;
        }
        if (score2 == 21) {
            printf("Player 2 wins!\n");
            break;
        }
    }

    return 0;
}