//Code Llama-13B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define PADDLE_SPEED 5

#define BALL_RADIUS 10
#define BALL_SPEED 5

#define PLAYER_SCORE_TEXT_X 200
#define PLAYER_SCORE_TEXT_Y 20
#define OPPONENT_SCORE_TEXT_X 600
#define OPPONENT_SCORE_TEXT_Y 20

#define MAX_SCORE 10

typedef struct {
    int x, y;
    int width, height;
    int speed;
} Paddle;

typedef struct {
    int x, y;
    int radius;
    int speed;
} Ball;

void render_paddle(Paddle paddle) {
    for (int i = 0; i < paddle.height; i++) {
        for (int j = 0; j < paddle.width; j++) {
            if (i == 0 || i == paddle.height - 1) {
                printf("-");
            } else if (j == 0 || j == paddle.width - 1) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void render_ball(Ball ball) {
    printf("O");
}

void render_score(int player_score, int opponent_score) {
    printf("Player Score: %d\n", player_score);
    printf("Opponent Score: %d\n", opponent_score);
}

void move_paddle(Paddle *paddle, int key) {
    switch (key) {
        case 'w':
            paddle->y -= PADDLE_SPEED;
            break;
        case 's':
            paddle->y += PADDLE_SPEED;
            break;
        default:
            break;
    }
}

void move_ball(Ball *ball) {
    ball->x += ball->speed;
    ball->y += ball->speed;
}

void update_ball(Ball *ball, Paddle paddle) {
    if (ball->x < 0 || ball->x > WINDOW_WIDTH - 1) {
        ball->speed *= -1;
    }
    if (ball->y < 0 || ball->y > WINDOW_HEIGHT - 1) {
        ball->speed *= -1;
    }
    if (ball->x < paddle.x + PADDLE_WIDTH && ball->x > paddle.x - PADDLE_WIDTH && ball->y > paddle.y - PADDLE_HEIGHT && ball->y < paddle.y + PADDLE_HEIGHT) {
        ball->speed *= -1;
    }
}

int main() {
    Paddle player_paddle = {
        .x = WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2,
        .y = WINDOW_HEIGHT - PADDLE_HEIGHT - 10,
        .width = PADDLE_WIDTH,
        .height = PADDLE_HEIGHT,
        .speed = PADDLE_SPEED
    };
    Paddle opponent_paddle = {
        .x = WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2,
        .y = 0,
        .width = PADDLE_WIDTH,
        .height = PADDLE_HEIGHT,
        .speed = PADDLE_SPEED
    };
    Ball ball = {
        .x = WINDOW_WIDTH / 2,
        .y = WINDOW_HEIGHT / 2,
        .radius = BALL_RADIUS,
        .speed = BALL_SPEED
    };
    int player_score = 0;
    int opponent_score = 0;
    srand(time(NULL));

    while (1) {
        move_paddle(&player_paddle, getchar());
        move_paddle(&opponent_paddle, rand() % 2 == 0 ? 'w' : 's');
        move_ball(&ball);
        update_ball(&ball, opponent_paddle);

        system("cls");
        render_paddle(player_paddle);
        render_paddle(opponent_paddle);
        render_ball(ball);
        render_score(player_score, opponent_score);

        if (ball.x < 0 || ball.x > WINDOW_WIDTH - 1 || ball.y < 0 || ball.y > WINDOW_HEIGHT - 1) {
            if (ball.x < 0) {
                opponent_score++;
            } else {
                player_score++;
            }
            if (player_score == MAX_SCORE || opponent_score == MAX_SCORE) {
                break;
            }
            ball.x = WINDOW_WIDTH / 2;
            ball.y = WINDOW_HEIGHT / 2;
            ball.speed = BALL_SPEED;
        }
    }

    printf("Game Over\n");
    printf("Player Score: %d\n", player_score);
    printf("Opponent Score: %d\n", opponent_score);

    return 0;
}