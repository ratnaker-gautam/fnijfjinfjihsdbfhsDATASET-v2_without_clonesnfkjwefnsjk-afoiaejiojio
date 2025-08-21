//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PADDLE_WIDTH 3
#define BRICK_WIDTH 1

char screen[HEIGHT][WIDTH];
int ball_x, ball_y;
int ball_dx, ball_dy;
int paddle_x;
int game_running = 1;

void *ball_movement(void *arg) {
    while (game_running) {
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Collision with walls
        if (ball_x <= 0 || ball_x >= WIDTH - 1) {
            ball_dx *= -1;
        }
        if (ball_y <= 0) {
            ball_dy *= -1;
        }

        // Collision with the paddle
        if (ball_y == HEIGHT - 1 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
            ball_dy *= -1;
        }

        // Ball out of bounds
        if (ball_y >= HEIGHT) {
            game_running = 0;
        }

        sleep(1);
    }
    return NULL;
}

void *user_input(void *arg) {
    while (game_running) {
        int ch = getch();
        switch (ch) {
            case KEY_LEFT:
                if (paddle_x > 0) {
                    paddle_x--;
                }
                break;
            case KEY_RIGHT:
                if (paddle_x < WIDTH - PADDLE_WIDTH) {
                    paddle_x++;
                }
                break;
            case 'q': // Quit the game
                game_running = 0;
                break;
        }
    }
    return NULL;
}

void draw_screen() {
    // Clear the screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = ' ';
        }
    }

    // Draw borders
    for (int i = 0; i < WIDTH; i++) {
        screen[0][i] = '-';
        screen[HEIGHT-1][i] = '-';
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        screen[HEIGHT-1][paddle_x + i] = '=';
    }

    // Draw ball
    screen[ball_y][ball_x] = 'O';

    // Print the screen
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            addch(screen[y][x]);
        }
        addch('\n');
    }
    refresh();
}

int main() {
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    // Initialize game variables
    srand(time(NULL));
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = (rand() % 2 == 0) ? 1 : -1; // Random direction
    ball_dy = 1;
    paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;

    pthread_t ball_thread, input_thread;

    // Create threads for ball movement and user input
    pthread_create(&ball_thread, NULL, ball_movement, NULL);
    pthread_create(&input_thread, NULL, user_input, NULL);

    // Game loop
    while (game_running) {
        draw_screen();
        usleep(200000); // Control game speed
    }

    // Clean up
    pthread_join(ball_thread, NULL);
    pthread_join(input_thread, NULL);
    endwin();

    printf("Game Over!\n");
    return 0;
}