//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: puzzling
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

int main() {
    int x, y, score = 0, speed = 2, direction = 1, board[WIDTH][HEIGHT],
        ball_x = WIDTH / 2, ball_y = HEIGHT - 1, ball_speed_x = 1,
        ball_speed_y = -1, game_over = 0;

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            board[x][y] = 0;
        }
    }

    board[ball_x][ball_y] = 1;

    while (!game_over) {
        system("clear");

        for (x = 0; x < WIDTH; x++) {
            for (y = 0; y < HEIGHT; y++) {
                if (board[x][y] == 1) {
                    printf("%c", '*');
                } else if (board[x][y] == 2) {
                    printf("%c", '#');
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        switch (direction) {
            case 1:
                ball_x++;
                break;
            case 2:
                ball_x--;
                break;
            case 3:
                ball_y--;
                break;
            case 4:
                ball_y++;
                break;
        }

        board[ball_x][ball_y] = 1;

        if (ball_x >= WIDTH - 1) {
            direction = 2;
            ball_speed_x *= -1;
        } else if (ball_x <= 0) {
            direction = 1;
            ball_speed_x *= -1;
        } else if (ball_y <= 0) {
            direction = 4;
            ball_speed_y *= -1;
        } else if (board[ball_x][ball_y] == 2) {
            direction = 3;
            ball_speed_y *= -1;
            score++;
        }

        if (score == 10) {
            game_over = 1;
        }

        sleep(speed);
    }

    system("clear");

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            printf("%c ", board[x][y]);
        }
        printf("\n");
    }

    printf("GAME OVER! Your score is: %d", score);
    return 0;
}