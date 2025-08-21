//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define SPEED 5
#define AI_SPEED 8
#define PI 3.14159265358979323846264338327950288419716939937510

// Game variables
int ball_x, ball_y, ball_dx, ball_dy;
int paddle_x, paddle_y;
int score1 = 0, score2 = 0;

// Function prototypes
void init_game();
void update_paddle_pos();
void update_ball_pos();
void check_collision();
void draw_paddle();
void draw_ball();
void draw_score();
void draw_game();

// AI
int ai_move = 0;
int ai_paddle_y = HEIGHT / 2;
int ai_paddle_x = 0;
int ai_speed = AI_SPEED;

int main() {
    init_game();

    while (1) {
        update_paddle_pos();
        update_ball_pos();
        check_collision();

        draw_game();
        getchar();
    }

    return 0;
}

void init_game() {
    ball_x = WIDTH / 2 - 10;
    ball_y = HEIGHT / 2 - 10;
    ball_dx = 0;
    ball_dy = SPEED;

    paddle_x = WIDTH / 2;
    paddle_y = HEIGHT / 2 - 10;

    ai_paddle_y = HEIGHT / 2;
    ai_paddle_x = WIDTH / 2;
}

void update_paddle_pos() {
    int key = getch();

    if (key == 'w') {
        paddle_y -= SPEED;
    } else if (key =='s') {
        paddle_y += SPEED;
    }

    if (paddle_y < 0) {
        paddle_y = 0;
    } else if (paddle_y > HEIGHT - 10) {
        paddle_y = HEIGHT - 10;
    }
}

void update_ball_pos() {
    ball_dx += AI_SPEED;
    ball_dy -= SPEED;

    if (ball_x <= 0) {
        ball_x = 0;
        ball_dx = -SPEED;
    } else if (ball_x >= WIDTH - 10) {
        ball_x = WIDTH - 10;
        ball_dx = SPEED;
    }

    if (ball_y <= 0) {
        ball_y = 0;
        ball_dy = SPEED;
    } else if (ball_y >= HEIGHT - 10) {
        ball_y = HEIGHT - 10;
        ball_dy = -SPEED;
    }
}

void check_collision() {
    if (ball_y >= 0 && ball_y <= HEIGHT - 10 &&
        ball_x >= 0 && ball_x <= WIDTH - 10 &&
        abs(ball_x - paddle_x) < 10) {
        if (ball_y + 10 >= paddle_y && ball_y - 10 <= paddle_y) {
            ball_dx *= -1;
        }
    }

    if (ball_y >= 0 && ball_y <= HEIGHT - 10 &&
        ball_x >= 0 && ball_x <= WIDTH - 10 &&
        abs(ball_x - ai_paddle_x) < 10) {
        if (ball_y + 10 >= ai_paddle_y && ball_y - 10 <= ai_paddle_y) {
            ball_dx *= -1;
        }
    }
}

void draw_paddle() {
    printf(" ");
    for (int i = 0; i < HEIGHT; i++) {
        if (i >= paddle_y && i <= paddle_y + 10) {
            printf(" _ ");
        } else {
            printf("   ");
        }
    }
    printf("\n");
}

void draw_ball() {
    int x = ball_x - 5, y = ball_y - 5;
    printf(" ");
    for (int i = 0; i < HEIGHT; i++) {
        if (i >= y && i <= y + 10) {
            printf(" _ ");
        } else {
            printf("   ");
        }
    }
    printf(" ");
    for (int i = 0; i < WIDTH; i++) {
        if (i >= x && i <= x + 10) {
            printf(" O ");
        } else {
            printf("   ");
        }
    }
    printf("\n");
}

void draw_score() {
    printf("Score: %d - %d\n", score1, score2);
}

void draw_game() {
    printf(" ");
    for (int i = 0; i < HEIGHT; i++) {
        if (i >= paddle_y && i <= paddle_y + 10) {
            printf(" _ ");
        } else {
            printf("   ");
        }
    }
    printf("\n");

    draw_paddle();
    draw_ball();
    draw_score();
}