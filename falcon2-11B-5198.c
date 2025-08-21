//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 500
#define HEIGHT 500

typedef struct {
    int x, y;
} Point;

int main() {
    Point ball, paddle1, paddle2, wall1, wall2;
    int paddle1x = 100, paddle2x = 100;
    int paddle1y = 300, paddle2y = 300;
    int ballx = 250, bally = 250;
    int score1 = 0, score2 = 0;

    srand(time(0));

    while (1) {
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                printf("%c", (char)i + (char)j);
            }
            printf("\n");
        }

        ball.x = rand() % WIDTH;
        ball.y = rand() % HEIGHT;
        paddle1.x = paddle1x;
        paddle1.y = paddle1y;
        paddle2.x = paddle2x;
        paddle2.y = paddle2y;
        wall1.x = 0;
        wall1.y = 0;
        wall2.x = WIDTH;
        wall2.y = 0;

        while (1) {
            // AI opponent
            int opponent_x = (rand() % (WIDTH - 10)) + 10;
            int opponent_y = (rand() % (HEIGHT - 10)) + 10;

            if (ball.x < opponent_x && ball.y > opponent_y && ball.y < opponent_y + 10) {
                ball.x = opponent_x;
                ball.y = opponent_y;
                paddle2.x = (rand() % (WIDTH - 10)) + 10;
                paddle2.y = (rand() % (HEIGHT - 10)) + 10;
            }

            // Player 1
            if (ball.x > paddle1.x && ball.y > paddle1.y && ball.y < paddle1.y + 10) {
                ball.x = paddle1.x;
                ball.y = paddle1.y;
            }

            // Player 2
            if (ball.x < paddle2.x && ball.y > paddle2.y && ball.y < paddle2.y + 10) {
                ball.x = paddle2.x;
                ball.y = paddle2.y;
            }

            // Collision detection
            if (ball.x < wall1.x || ball.x > wall2.x || ball.y < wall1.y || ball.y > wall2.y) {
                break;
            }

            // Scoring
            if (ball.x < paddle1.x + 5 && ball.x > paddle1.x - 5 && ball.y > paddle1.y && ball.y < paddle1.y + 10) {
                score1++;
                printf("Player 1 score: %d\n", score1);
                ball.x = rand() % WIDTH;
                ball.y = rand() % HEIGHT;
                paddle1.x = 100;
                paddle1.y = 300;
            }
            if (ball.x < paddle2.x + 5 && ball.x > paddle2.x - 5 && ball.y > paddle2.y && ball.y < paddle2.y + 10) {
                score2++;
                printf("Player 2 score: %d\n", score2);
                ball.x = rand() % WIDTH;
                ball.y = rand() % HEIGHT;
                paddle2.x = 100;
                paddle2.y = 300;
            }
        }

        // Display scores
        printf("Player 1 score: %d\n", score1);
        printf("Player 2 score: %d\n", score2);

        // Wait for 0.5 seconds
        sleep(0.5);
    }

    return 0;
}