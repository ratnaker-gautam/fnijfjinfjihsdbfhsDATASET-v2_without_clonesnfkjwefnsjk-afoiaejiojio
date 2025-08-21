//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));
    int width = 800, height = 600, ball_speed_x = 2, ball_speed_y = 2;
    int ball_x = 400, ball_y = 300;
    int paddle_x = 100, paddle_y = 400;
    int paddle_width = 10, paddle_height = 50;
    int ball_width = 5, ball_height = 5;
    int score = 0;

    char *paddle = (char *)malloc(paddle_width * paddle_height);
    char *ball = (char *)malloc(ball_width * ball_height);
    char *background = (char *)malloc(width * height);

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            int r = rand() % 255;
            int g = rand() % 255;
            int b = rand() % 255;
            background[i * width + j] = (char)((r << 16) | (g << 8) | b);
        }
    }

    while (1) {
        int key = getch();

        if (key == 'w') {
            paddle_y -= paddle_height;
        } else if (key =='s') {
            paddle_y += paddle_height;
        }

        if (paddle_y + paddle_height >= height - 1) {
            paddle_y = height - 1 - paddle_height;
        } else if (paddle_y < 0) {
            paddle_y = 0;
        }

        ball_x += ball_speed_x;
        ball_y += ball_speed_y;

        if (ball_x >= width - 1 - ball_width || ball_x <= 0 || ball_y >= height - 1 - ball_height || ball_y <= 0) {
            ball_speed_x = -ball_speed_x;
            ball_speed_y = -ball_speed_y;
        }

        if (paddle_x <= 0) {
            paddle_x = 0;
        } else if (paddle_x + paddle_width >= width - 1) {
            paddle_x = width - 1 - paddle_width;
        }

        if (ball_x >= paddle_x && ball_x + ball_width <= paddle_x + paddle_width && ball_y >= paddle_y && ball_y + ball_height <= paddle_y + paddle_height) {
            ball_speed_x = -ball_speed_x;
            ball_speed_y = -ball_speed_y;
            score++;
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (ball[i * width + j] == (char)0) {
                    background[i * width + j] = (char)0;
                }
            }
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (paddle[i * width + j] == (char)0) {
                    background[i * width + j] = (char)0;
                }
            }
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (background[i * width + j] == (char)0) {
                    background[i * width + j] = (char)255;
                }
            }
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (ball[i * width + j] == (char)255) {
                    ball[i * width + j] = (char)0;
                }
            }
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (paddle[i * width + j] == (char)255) {
                    paddle[i * width + j] = (char)0;
                }
            }
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (background[i * width + j] == (char)255) {
                    background[i * width + j] = (char)0;
                }
            }
        }

        if (score == 10) {
            printf("Congratulations! You win!\n");
            break;
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (background[i * width + j] == (char)0) {
                    background[i * width + j] = (char)255;
                }
            }
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (ball[i * width + j] == (char)255) {
                    ball[i * width + j] = (char)0;
                }
            }
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (paddle[i * width + j] == (char)255) {
                    paddle[i * width + j] = (char)0;
                }
            }
        }

        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                if (background[i * width + j] == (char)255) {
                    background[i * width + j] = (char)0;
                }
            }
        }

        printf("Score: %d\n", score);
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                printf("%c", background[i * width + j]);
            }
            printf("\n");
        }
    }

    free(paddle);
    free(ball);
    free(background);

    return 0;
}