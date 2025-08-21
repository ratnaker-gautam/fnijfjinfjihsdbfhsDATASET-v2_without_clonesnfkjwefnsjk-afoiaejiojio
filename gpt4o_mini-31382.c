//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void clear_screen() {
    printf("\033[H\033[J");
}

void move_cursor(int x, int y) {
    printf("\033[%d;%dH", y, x);
}

void draw_paddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        move_cursor(paddle->x, paddle->y + i);
        printf("|");
    }
}

void draw_ball(Ball *ball) {
    move_cursor(ball->x, ball->y);
    printf("O");
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        ai->y = ai->y > 1 ? ai->y - BALL_SPEED : ai->y;  // Move up
    } else if (ball->y >= ai->y + PADDLE_HEIGHT) {
        ai->y = ai->y + BALL_SPEED < HEIGHT - PADDLE_HEIGHT ? ai->y + BALL_SPEED : ai->y; // Move down
    }
}

void play_game() {
    Paddle player = {WIDTH - 1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {0, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    int ball_velocity_x = -1, ball_velocity_y = 1;

    while (1) {
        clear_screen();
        draw_paddle(&player);
        draw_paddle(&ai);
        draw_ball(&ball);
        fflush(stdout);
        usleep(50000); // Game speed

        // Ball movement
        ball.x += ball_velocity_x;
        ball.y += ball_velocity_y;

        // Ball collision with top and bottom walls
        if (ball.y <= 1 || ball.y >= HEIGHT - 1) {
            ball_velocity_y = -ball_velocity_y;
        }

        // Ball collision with paddles
        if (ball.x == player.x && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ball_velocity_x = -ball_velocity_x;
        }
        if (ball.x == ai.x && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ball_velocity_x = -ball_velocity_x;
        }

        // Check for player input
        if (kbhit()) {
            int ch = getchar();
            if (ch == 'w' && player.y > 1) {
                player.y -= BALL_SPEED; // Move player paddle up
            }
            if (ch == 's' && player.y + PADDLE_HEIGHT < HEIGHT) {
                player.y += BALL_SPEED; // Move player paddle down
            }
            if (ch == 'q') {
                break; // Quit game
            }
        }

        // Update AI
        update_ai(&ai, &ball);
    }
}

int main() {
    printf("Welcome to C Pong Game!\n");
    printf("Controls: 'W' to move up, 'S' to move down, 'Q' to quit.\n");
    play_game();
    return 0;
}