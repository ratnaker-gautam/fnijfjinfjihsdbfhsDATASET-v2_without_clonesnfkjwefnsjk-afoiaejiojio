//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <curses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_LENGTH 5

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void draw_border() {
    for (int i = 0; i < WIDTH + 2; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT + 1, i, "#");
    }
    for (int i = 0; i < HEIGHT + 2; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH + 1, "#");
    }
}

void draw_ball(Ball ball) {
    mvprintw(ball.y + 1, ball.x + 1, "O");
}

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_LENGTH; i++) {
        mvprintw(paddle.y + i + 1, paddle.x + 1, "|");
    }
}

void clear_ball(Ball ball) {
    mvprintw(ball.y + 1, ball.x + 1, " ");
}

void clear_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_LENGTH; i++) {
        mvprintw(paddle.y + i + 1, paddle.x + 1, " ");
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    timeout(100);
    
    Ball ball = {WIDTH / 2 - 1, HEIGHT / 2 - 1};
    Paddle player = {1, HEIGHT / 2 - PADDLE_LENGTH / 2};
    Paddle ai = {WIDTH - 3, HEIGHT / 2 - PADDLE_LENGTH / 2};

    int ball_dir_x = 1, ball_dir_y = 1;
    int ch;

    while (1) {
        clear_ball(ball);
        ball.x += ball_dir_x;
        ball.y += ball_dir_y;

        // AI logic for paddle movement
        if (ball.y < ai.y) {
            ai.y = ai.y > 1 ? ai.y - 1 : 1;
        } else if (ball.y > ai.y + PADDLE_LENGTH - 1) {
            ai.y = ai.y < HEIGHT - PADDLE_LENGTH ? ai.y + 1 : HEIGHT - PADDLE_LENGTH;
        }

        // Collision detection
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ball_dir_y *= -1; // Bounce off top/bottom
        }
        if (ball.x <= 0 || ball.x >= WIDTH - 1) {
            ball_dir_x *= -1; // Bounce off paddles
        }

        if (ball.x == player.x && ball.y >= player.y && ball.y < player.y + PADDLE_LENGTH) {
            ball_dir_x = 1;
        } else if (ball.x == ai.x && ball.y >= ai.y && ball.y < ai.y + PADDLE_LENGTH) {
            ball_dir_x = -1;
        }

        // Player movement
        ch = getch();
        switch (ch) {
            case 'w':
                if (player.y > 1) player.y--;
                break;
            case 's':
                if (player.y < HEIGHT - PADDLE_LENGTH) player.y++;
                break;
            case 27: // ESC key
                goto end;
        }

        draw_border();
        draw_ball(ball);
        draw_paddle(player);
        draw_paddle(ai);
        refresh();
        usleep(50000); // Control game speed
    }

end:
    endwin();
    return 0;
}