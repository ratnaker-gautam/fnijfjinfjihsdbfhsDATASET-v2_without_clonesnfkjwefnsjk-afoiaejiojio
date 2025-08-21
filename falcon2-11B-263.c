//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: synchronous
#include <stdio.h>

int main() {
    int width = 20;
    int height = 10;
    int ball_x = (width - 1) / 2;
    int ball_y = (height - 1) / 2;
    int paddle_x = (width - 1) / 2;
    int paddle_y = 0;
    int score = 0;

    while (1) {
        // Draw background
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if ((j == 0 || j == width - 1 || i == 0 || i == height - 1) && (j!= ball_x || j!= paddle_x || i!= ball_y || i!= paddle_y))
                    printf(" ");
                else
                    printf("#");
            }
            printf("\n");
        }

        // Draw ball
        printf(" ");
        printf("*");
        printf("\n");

        // Draw paddle
        printf(" ");
        printf("|");
        printf(" ");

        // Move ball
        if (ball_x == paddle_x || ball_y == paddle_y) {
            if (ball_x == paddle_x && ball_y == paddle_y)
                ball_y = (height - 1) / 2;
            else if (ball_x == paddle_x)
                ball_x = (width - 1) / 2;
            else
                ball_y = (height - 1) / 2;
        }
        else {
            ball_x = (width - 1) / 2;
            ball_y = (height - 1) / 2;
        }

        // Move paddle
        if (paddle_y == 0)
            paddle_y = (height - 1) / 2;
        else if (paddle_y == (height - 1) / 2)
            paddle_y = 0;

        // Move ball and check collision
        if (ball_x == width - 1) {
            if (ball_y == 0)
                ball_y = height - 1;
            else if (ball_y == height - 1)
                ball_y = 0;
        }
        else if (ball_x == 0) {
            if (ball_y == 0)
                ball_y = height - 1;
            else if (ball_y == height - 1)
                ball_y = 0;
        }
        else if (ball_x == paddle_x) {
            if (ball_y == paddle_y) {
                score++;
            }
        }
        else if (ball_y == 0 || ball_y == height - 1) {
            if (ball_x == 0)
                score++;
            else if (ball_x == width - 1)
                score++;
        }

        // Print score
        printf("Score: %d\n", score);
    }

    return 0;
}