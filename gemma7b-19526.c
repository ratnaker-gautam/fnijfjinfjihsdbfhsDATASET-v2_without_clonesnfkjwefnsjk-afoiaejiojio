//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 32

#define PADDLE_WIDTH 8
#define PADDLE_HEIGHT 20

#define BALL_SIZE 10

void draw_paddle(int x, int y, int w, int h) {
    for (int i = x; i < x + w; i++) {
        for (int j = y; j < y + h; j++) {
            printf("%c", '*');
        }
        printf("\n");
    }
}

void draw_ball(int x, int y) {
    printf("%c", 'o');
    printf("  ");
    printf("%c", 'o');
    printf("\n");
    printf("  |   |");
    printf("  |   |");
    printf("  |   |");
    printf("\n");
}

int main() {
    int x_paddle_1 = 10;
    int y_paddle_1 = HEIGHT - 10;
    int x_paddle_2 = WIDTH - PADDLE_WIDTH - 10;
    int y_paddle_2 = HEIGHT - 10;
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT / 2;

    time_t t;
    srand(time(NULL));

    while (1) {
        draw_paddle(x_paddle_1, y_paddle_1, PADDLE_WIDTH, PADDLE_HEIGHT);
        draw_paddle(x_paddle_2, y_paddle_2, PADDLE_WIDTH, PADDLE_HEIGHT);
        draw_ball(x_ball, y_ball);

        int direction = rand() % 2;
        switch (direction) {
            case 0:
                x_ball--;
                break;
            case 1:
                x_ball++;
                break;
        }

        if (x_ball < 0) {
            x_ball = 0;
            y_paddle_2++;
        } else if (x_ball >= WIDTH - BALL_SIZE) {
            x_ball = WIDTH - BALL_SIZE;
            y_paddle_1++;
        }

        if (y_paddle_1 > HEIGHT - PADDLE_HEIGHT) {
            y_paddle_1 = HEIGHT - PADDLE_HEIGHT;
            printf("Game Over! Player 1 wins!");
            break;
        } else if (y_paddle_2 > HEIGHT - PADDLE_HEIGHT) {
            y_paddle_2 = HEIGHT - PADDLE_HEIGHT;
            printf("Game Over! Player 2 wins!");
            break;
        }

        sleep(0.05);
    }

    return 0;
}