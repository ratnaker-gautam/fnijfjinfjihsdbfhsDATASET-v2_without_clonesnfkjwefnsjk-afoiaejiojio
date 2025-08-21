//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PADDLE_HEIGHT 20
#define PADDLE_WIDTH 5
#define PADDLE_POSITION_X 10
#define PADDLE_POSITION_Y 10
#define PADDLE_COLOR 'o'
#define PADDLE_BALL_COLOR 'X'
#define BALL_SIZE 5
#define BALL_COLOR '*'
#define SCORE_WIDTH 15
#define SCORE_HEIGHT 5
#define SCORE_POSITION_X 10
#define SCORE_POSITION_Y 30
#define SCORE_COLOR 'S'

void draw_paddle(int x, int y, int height, int width, char color) {
    int i;
    for (i = 0; i < height; i++) {
        putchar(color);
        if (i!= height - 1)
            putchar(10);
    }
    for (i = 0; i < width; i++) {
        putchar(10);
        if (i!= width - 1)
            putchar(color);
    }
}

void draw_ball(int x, int y, int size, char color) {
    int i;
    for (i = 0; i < size; i++) {
        putchar(color);
        if (i!= size - 1)
            putchar(10);
    }
}

void draw_score(int x, int y, int width, int height, char color) {
    int i;
    for (i = 0; i < width; i++) {
        putchar(10);
        if (i!= width - 1)
            putchar(color);
    }
    for (i = 0; i < height; i++) {
        putchar(10);
        if (i!= height - 1)
            putchar(color);
    }
}

void draw_game_over() {
    draw_paddle(0, 0, PADDLE_HEIGHT, PADDLE_WIDTH, PADDLE_COLOR);
    draw_ball(0, 0, BALL_SIZE, BALL_COLOR);
    draw_score(SCORE_POSITION_X, SCORE_POSITION_Y, SCORE_WIDTH, SCORE_HEIGHT, SCORE_COLOR);
    putchar(10);
}

int main() {
    int score_player_1 = 0;
    int score_player_2 = 0;
    int paddle_x = PADDLE_POSITION_X;
    int paddle_y = PADDLE_POSITION_Y;
    int ball_x = PADDLE_POSITION_X + PADDLE_WIDTH / 2;
    int ball_y = PADDLE_POSITION_Y + PADDLE_HEIGHT / 2;
    int ball_speed_x = 2;
    int ball_speed_y = 2;
    int player_1_won = 0;
    int player_2_won = 0;

    while (player_1_won == 0 && player_2_won == 0) {
        // Player 1
        while (paddle_x <= BALL_SIZE && paddle_y >= 0) {
            draw_game_over();
            printf("Player 1: %d\n", score_player_1);
            printf("Player 2: %d\n", score_player_2);
            printf("Press 'S' to serve, 'P' to play, 'Q' to quit\n");
            int key = getchar();
            if (key == 'S') {
                ball_x = PADDLE_POSITION_X + PADDLE_WIDTH / 2;
                ball_y = PADDLE_POSITION_Y + PADDLE_HEIGHT / 2;
                ball_speed_x = 2;
                ball_speed_y = 2;
            } else if (key == 'P') {
                paddle_x += 2;
            } else if (key == 'Q') {
                break;
            }
        }

        // Player 2
        while (paddle_x <= BALL_SIZE && paddle_y >= 0) {
            draw_game_over();
            printf("Player 1: %d\n", score_player_1);
            printf("Player 2: %d\n", score_player_2);
            printf("Press 'S' to serve, 'P' to play, 'Q' to quit\n");
            int key = getchar();
            if (key == 'S') {
                ball_x = PADDLE_POSITION_X + PADDLE_WIDTH / 2;
                ball_y = PADDLE_POSITION_Y + PADDLE_HEIGHT / 2;
                ball_speed_x = 2;
                ball_speed_y = 2;
            } else if (key == 'P') {
                paddle_x -= 2;
            } else if (key == 'Q') {
                break;
            }
        }

        // Move ball
        ball_y += ball_speed_y;
        ball_x += ball_speed_x;

        // Check for collision
        if (ball_x >= PADDLE_POSITION_X + PADDLE_WIDTH - BALL_SIZE ||
            ball_x <= PADDLE_POSITION_X - BALL_SIZE) {
            ball_speed_x = -ball_speed_x;
        }

        // Check for collision with top or bottom
        if (ball_y <= PADDLE_POSITION_Y - BALL_SIZE ||
            ball_y >= PADDLE_POSITION_Y + PADDLE_HEIGHT + BALL_SIZE) {
            ball_speed_y = -ball_speed_y;
        }

        // Check for collision with player's paddle
        if (ball_y >= PADDLE_POSITION_Y && ball_y <= PADDLE_POSITION_Y + PADDLE_HEIGHT &&
            ball_x >= PADDLE_POSITION_X && ball_x <= PADDLE_POSITION_X + PADDLE_WIDTH) {
            ball_speed_x = -ball_speed_x;
            score_player_1++;
        } else if (ball_y >= PADDLE_POSITION_Y && ball_y <= PADDLE_POSITION_Y + PADDLE_HEIGHT &&
            ball_x >= PADDLE_POSITION_X && ball_x <= PADDLE_POSITION_X + PADDLE_WIDTH) {
            ball_speed_x = -ball_speed_x;
            score_player_2++;
        }

        // Check for winner
        if (score_player_1 >= 10 || score_player_2 >= 10) {
            if (score_player_1 >= 10) {
                player_1_won = 1;
            } else {
                player_2_won = 1;
            }
        }

        // Clear screen
        system("clear");
    }

    if (player_1_won == 1) {
        printf("Player 1 wins!\n");
    } else {
        printf("Player 2 wins!\n");
    }

    return 0;
}