//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

int main() {
    int screen_width = SCREEN_WIDTH;
    int screen_height = SCREEN_HEIGHT;

    srand(time(NULL));

    int ball_x = (screen_width / 2) - 10;
    int ball_y = (screen_height / 2) - 10;
    int ball_speed_x = 2;
    int ball_speed_y = 2;

    int paddle_y = (screen_height / 2) - 40;
    int paddle_width = 100;
    int paddle_height = 10;
    int paddle_speed = 5;

    int bricks_x = 0;
    int bricks_y = 0;
    int bricks_width = 50;
    int bricks_height = 20;
    int bricks_speed = 2;
    int bricks_points = 100;

    int score = 0;

    while (1) {
        if (ball_x + ball_speed_x < 0 || ball_x + ball_speed_x > screen_width || ball_y + ball_speed_y < 0 || ball_y + ball_speed_y > screen_height) {
            ball_speed_x = -ball_speed_x;
            ball_speed_y = -ball_speed_y;
        }

        if (paddle_y + paddle_speed < 0 || paddle_y + paddle_speed > screen_height) {
            paddle_speed = -paddle_speed;
        }

        if (ball_x >= paddle_width - 10 && ball_x + 20 <= paddle_width + 10 && ball_y >= paddle_y && ball_y + 20 <= paddle_y + paddle_height) {
            ball_speed_x = -ball_speed_x;
            ball_speed_y = -ball_speed_y;
        }

        if (ball_x <= 0 || ball_x + 20 >= screen_width) {
            score += bricks_points;
        }

        if (ball_y <= 0 || ball_y + 20 >= screen_height) {
            score += bricks_points;
        }

        if (ball_x >= (screen_width / 2) - 10 && ball_x + 20 <= (screen_width / 2) + 10 && ball_y >= (screen_height / 2) - 10 && ball_y + 20 <= (screen_height / 2) + 10) {
            score += bricks_points;
        }

        if (bricks_y >= screen_height) {
            bricks_x = rand() % (screen_width / 2) - (screen_width / 2);
            bricks_y = rand() % (screen_height / 2) - (screen_height / 2);
            bricks_points = rand() % (bricks_points * 2) + 50;
        }

        bricks_y += bricks_speed;

        if (bricks_y >= screen_height - bricks_height) {
            bricks_y = screen_height - bricks_height;
        }

        if (ball_x + 10 >= bricks_x && ball_x + 20 <= bricks_x + bricks_width && ball_y + 10 >= bricks_y && ball_y + 20 <= bricks_y + bricks_height) {
            ball_speed_x = -ball_speed_x;
            ball_speed_y = -ball_speed_y;
            bricks_x = rand() % (screen_width / 2) - (screen_width / 2);
            bricks_y = rand() % (screen_height / 2) - (screen_height / 2);
            bricks_points = rand() % (bricks_points * 2) + 50;
        }

        if (bricks_y <= 0) {
            bricks_x = rand() % (screen_width / 2) - (screen_width / 2);
            bricks_y = rand() % (screen_height / 2) - (screen_height / 2);
            bricks_points = rand() % (bricks_points * 2) + 50;
        }

        if (ball_x >= (screen_width / 2) - 10 && ball_x + 20 <= (screen_width / 2) + 10 && ball_y >= (screen_height / 2) - 10 && ball_y + 20 <= (screen_height / 2) + 10) {
            score += bricks_points;
        }

        if (paddle_y >= screen_height - paddle_height) {
            paddle_y = screen_height - paddle_height;
        }

        printf("%d\n", score);
        fflush(stdout);
        sleep(0.1);

        for (int i = 0; i < 50; i++) {
            for (int j = 0; j < screen_height; j++) {
                printf("#");
            }
            printf("\n");
        }
    }

    return 0;
}