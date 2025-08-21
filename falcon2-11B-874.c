//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

int main() {
    int ball_x = (WIDTH/2);
    int ball_y = (HEIGHT/2);
    int paddle_x = WIDTH - 1;
    int paddle_y = 0;
    int ai_paddle_x = WIDTH - 1;
    int ai_paddle_y = 0;
    int score = 0;

    while(1) {
        printf("\033[2J");
        printf("\033[1;1H");
        printf("\033[1;47;30m");
        printf("CyberPong - Pong Game in Cyberpunk Style\n");
        printf("Press Q to Quit\n");
        printf("Ball Position: (%d, %d)\n", ball_x, ball_y);
        printf("Paddle Position: (%d, %d)\n", paddle_x, paddle_y);
        printf("AI Paddle Position: (%d, %d)\n", ai_paddle_x, ai_paddle_y);
        printf("Score: %d\n", score);

        printf("\033[1;1H");
        printf("\033[1;37m");

        srand(time(NULL));
        int rand_x = rand() % (WIDTH - 1);
        int rand_y = rand() % (HEIGHT - 1);

        if (rand_x > (WIDTH/2)) {
            rand_x = rand_x - 1;
        }

        if (rand_y > (HEIGHT/2)) {
            rand_y = rand_y - 1;
        }

        if (rand_y > (ai_paddle_y + 1) && rand_x > (ai_paddle_x + 1) && rand_x < (ai_paddle_x + (WIDTH - 1))) {
            if (rand_y < (ai_paddle_y + 1)) {
                score++;
            }
        }

        if (rand_y > (paddle_y + 1) && rand_x > (paddle_x + 1) && rand_x < (paddle_x + (WIDTH - 1))) {
            if (rand_y < (paddle_y + 1)) {
                score++;
            }
        }

        if (rand_y < (HEIGHT/2)) {
            if (rand_x > (WIDTH/2) && rand_x < (WIDTH/2) + 1) {
                ball_x = (WIDTH/2);
                ball_y = (rand_y + 1);
                score = 0;
            } else {
                ball_x = rand_x;
                ball_y = rand_y;
            }
        } else {
            if (rand_x > (WIDTH/2) && rand_x < (WIDTH/2) + 1) {
                ball_x = (WIDTH/2);
                ball_y = (HEIGHT/2);
                score = 0;
            } else {
                ball_x = rand_x;
                ball_y = rand_y;
            }
        }

        if (ball_x < 0 || ball_x > WIDTH - 1 || ball_y < 0 || ball_y > HEIGHT - 1) {
            if (ball_x < 0) {
                ball_x = WIDTH - 1;
            } else if (ball_x > WIDTH - 1) {
                ball_x = 0;
            } else if (ball_y < 0) {
                ball_y = HEIGHT - 1;
            } else if (ball_y > HEIGHT - 1) {
                ball_y = 0;
            }
        }

        if (ball_x == (WIDTH/2) && ball_y == (HEIGHT/2)) {
            score++;
        }

        if (score == 5) {
            printf("\033[2J");
            printf("\033[1;1H");
            printf("\033[1;47;30m");
            printf("Game Over!\n");
            printf("Score: %d\n", score);
            printf("AI Wins!\n");
            break;
        }

        if (score == 10) {
            printf("\033[2J");
            printf("\033[1;1H");
            printf("\033[1;47;30m");
            printf("Game Over!\n");
            printf("Score: %d\n", score);
            printf("You Win!\n");
            break;
        }

        if (getchar() == 'Q') {
            printf("\033[2J");
            printf("\033[1;1H");
            printf("\033[1;47;30m");
            printf("Game Over!\n");
            printf("Score: %d\n", score);
            printf("You Win!\n");
            break;
        }

        printf("\033[1;47;30m");
        printf("AI Score: %d\n", score);
        printf("Your Score: %d\n", score);
        printf("\033[1;37m");
    }

    return 0;
}