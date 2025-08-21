//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_HEIGHT 5
#define BALL_SIZE 2

typedef enum {
    UP,
    DOWN
} Direction;

struct Ball {
    int x, y;
    Direction dx, dy;
};

struct Paddle {
    int x, y;
};

void init_ball(struct Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = (rand() % 2) * 2 - 1;
    ball->dy = (rand() % 2) * 2 - 1;
}

void init_paddle(struct Paddle *paddle) {
    paddle->x = WIDTH / 2;
    paddle->y = HEIGHT - PADDLE_HEIGHT;
}

void move_ball(struct Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x < 0 || ball->x >= WIDTH) {
        ball->dx = -ball->dx;
    }

    if (ball->y < 0 || ball->y >= HEIGHT) {
        ball->dy = -ball->dy;
    }
}

void move_paddle(struct Paddle *paddle, int direction) {
    if (direction == UP) {
        paddle->y--;
    } else if (direction == DOWN) {
        paddle->y++;
    }

    if (paddle->y < 0) {
        paddle->y = 0;
    } else if (paddle->y >= HEIGHT - PADDLE_HEIGHT) {
        paddle->y = HEIGHT - PADDLE_HEIGHT;
    }
}

int check_collision(struct Ball *ball, struct Paddle *paddle) {
    return ball->x >= paddle->x && ball->x <= paddle->x + PADDLE_HEIGHT &&
           ball->y >= paddle->y && ball->y <= paddle->y + PADDLE_HEIGHT;
}

int main() {
    srand(time(NULL));

    struct Ball ball;
    init_ball(&ball);

    struct Paddle paddle;
    init_paddle(&paddle);

    int score = 0;

    while (1) {
        system("cls");

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == 0 || i == HEIGHT - 1) {
                    printf("-");
                } else if (j == 0 || j == WIDTH - 1) {
                    printf("|");
                } else if (i == ball.y && j == ball.x) {
                    printf("O");
                } else if (i >= paddle.y && i < paddle.y + PADDLE_HEIGHT && j == paddle.x) {
                    printf("|");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        printf("Score: %d\n", score);

        int direction = rand() % 2;
        move_paddle(&paddle, direction);

        move_ball(&ball);

        if (check_collision(&ball, &paddle)) {
            score++;
            ball.dx = -ball.dx;
        } else if (ball.x < 0 || ball.x >= WIDTH) {
            printf("Game over!\n");
            break;
        }
    }

    return 0;
}