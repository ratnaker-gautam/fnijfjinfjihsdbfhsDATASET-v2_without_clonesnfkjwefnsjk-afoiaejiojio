//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>

#define WIDTH 80
#define HEIGHT 25
#define NUM_BALLS 5
#define NUM_BRICKS 10
#define MAX_SPEED 10
#define MAX_MOVES 100

struct ball {
    int x, y, dx, dy;
};

struct brick {
    int x, y;
};

int main() {
    srand(time(NULL));

    int screen[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            screen[i][j] = 0;
        }
    }

    struct ball balls[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i].x = rand() % WIDTH;
        balls[i].y = rand() % HEIGHT;
        balls[i].dx = (rand() % (2 * MAX_SPEED)) - MAX_SPEED;
        balls[i].dy = (rand() % (2 * MAX_SPEED)) - MAX_SPEED;
    }

    struct brick bricks[NUM_BRICKS];
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = rand() % WIDTH;
        bricks[i].y = rand() % HEIGHT;
    }

    int paddle_x = WIDTH / 2;
    int paddle_y = HEIGHT - 1;

    int score = 0;
    int moves = 0;

    fd_set rfds;
    struct timeval tv;

    while (moves < MAX_MOVES) {
        // Clear the screen
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                screen[i][j] = 0;
            }
        }

        // Draw the bricks
        for (int i = 0; i < NUM_BRICKS; i++) {
            screen[bricks[i].x][bricks[i].y] = 1;
        }

        // Draw the paddle
        for (int i = 0; i < 4; i++) {
            screen[paddle_x + i][paddle_y] = 1;
        }

        // Draw the balls
        for (int i = 0; i < NUM_BALLS; i++) {
            screen[balls[i].x][balls[i].y] = 1;
        }

        // Print the screen
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", screen[j][i] ? '#' : ' ');
            }
            printf("\n");
        }

        // Check for input
        FD_ZERO(&rfds);
        FD_SET(0, &rfds);
        tv.tv_sec = 0;
        tv.tv_usec = 100000;
        select(1, &rfds, NULL, NULL, &tv);
        if (FD_ISSET(0, &rfds)) {
            char c = getchar();
            if (c == 'a') {
                paddle_x--;
                if (paddle_x < 0) {
                    paddle_x = 0;
                }
            } else if (c == 'd') {
                paddle_x++;
                if (paddle_x > WIDTH - 4) {
                    paddle_x = WIDTH - 4;
                }
            }
        }

        // Update the balls
        for (int i = 0; i < NUM_BALLS; i++) {
            balls[i].x += balls[i].dx;
            balls[i].y += balls[i].dy;

            // Check for collision with the walls
            if (balls[i].x < 0 || balls[i].x >= WIDTH) {
                balls[i].dx = -balls[i].dx;
            }
            if (balls[i].y < 0) {
                balls[i].dy = -balls[i].dy;
            }
            if (balls[i].y >= HEIGHT) {
                moves++;
            }

            // Check for collision with the paddle
            for (int j = 0; j < 4; j++) {
                if (balls[i].x == paddle_x + j && balls[i].y == paddle_y) {
                    balls[i].dy = -balls[i].dy;
                }
            }

            // Check for collision with the bricks
            for (int j = 0; j < NUM_BRICKS; j++) {
                if (balls[i].x == bricks[j].x && balls[i].y == bricks[j].y) {
                    balls[i].dx = -balls[i].dx;
                    balls[i].dy = -balls[i].dy;
                    bricks[j].x = -1;
                    bricks[j].y = -1;
                    score++;
                }
            }
        }

        // Check for game over
        if (moves >= MAX_MOVES) {
            printf("Game over!\n");
            return 0;
        }

        // Check for victory
        if (score == NUM_BRICKS) {
            printf("Victory!\n");
            return 0;
        }
    }

    return 0;
}