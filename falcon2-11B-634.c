//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int ballx = 100;
int bally = 100;
int paddlex = 100;
int paddley = 100;
int paddle_speed = 5;
int paddle_height = 10;
int paddle_width = 2;
int ball_speed = 5;
int game_over = 0;

void display_paddle(int x, int y, int width, int height) {
    printf("+");
    for (int i = 0; i < height; i++) {
        printf("-");
    }
    printf("+");
    printf("\n");
}

void display_ball(int x, int y) {
    printf("*");
    printf("\n");
}

void move_paddle(int key) {
    if (key == 'w') {
        paddley -= paddle_speed;
    }
    if (key =='s') {
        paddley += paddle_speed;
    }
}

void move_ball() {
    if (bally + ball_speed > 200) {
        bally = 200 - ball_speed;
    }
    if (bally - ball_speed < 0) {
        bally = 0 + ball_speed;
    }
    if (ballx + ball_speed > 200) {
        ballx = 200 - ball_speed;
    }
    if (ballx - ball_speed < 0) {
        ballx = 0 + ball_speed;
    }
}

int main() {
    srand(time(0));
    int score1 = 0;
    int score2 = 0;

    while (!game_over) {
        printf("\033[H\033[J");
        display_paddle(paddlex, paddley, paddle_width, paddle_height);
        display_ball(ballx, bally);
        printf("Score: %d - %d\n", score1, score2);
        printf("Press w/s to move paddle\n");
        int key = getchar();
        move_paddle(key);
        move_ball();

        if (ballx == 100 && bally == 100) {
            score1++;
        }
        if (ballx == 200 && bally == 100) {
            score2++;
        }
        if (score1 == 10 || score2 == 10) {
            game_over = 1;
        }
    }

    printf("\nGame Over. Score: %d - %d\n", score1, score2);

    return 0;
}