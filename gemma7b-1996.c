//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

// Player 1 (left) paddle
int p1_x = 0;
int p1_y = HEIGHT / 2 - 1;

// Player 2 (right) paddle
int p2_x = WIDTH - 1;
int p2_y = HEIGHT / 2 - 1;

// Ball position
int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2 - 1;

// Ball speed
int ball_dx = 1;
int ball_dy = -1;

// AI difficulty
int ai_difficulty = 3;

void draw_screen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ball_x && y == ball_y) {
                printf("O ");
            } else if (x == p1_x && y == p1_y) {
                printf("P ");
            } else if (x == p2_x && y == p2_y) {
                printf("Q ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void move_ball() {
    ball_x += ball_dx * 0.1;
    ball_y += ball_dy * 0.1;

    if (ball_x >= WIDTH - 1) {
        ball_dx *= -1;
    } else if (ball_x <= 0) {
        ball_dx *= -1;
    }

    if (ball_y >= HEIGHT - 1) {
        ball_dy *= -1;
    } else if (ball_y <= 0) {
        ball_dy *= -1;
    }
}

void ai_move() {
    if (ball_y - p2_y > ai_difficulty) {
        p2_y++;
    } else if (ball_y - p2_y < ai_difficulty) {
        p2_y--;
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        draw_screen();
        move_ball();
        ai_move();

        if (ball_x == p1_x && ball_y == p1_y) {
            printf("Player 1 won!");
            break;
        } else if (ball_x == p2_x && ball_y == p2_y) {
            printf("Player 2 won!");
            break;
        }
    }

    return 0;
}