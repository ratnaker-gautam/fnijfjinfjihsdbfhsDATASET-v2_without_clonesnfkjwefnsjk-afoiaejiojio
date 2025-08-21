//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define EMPTY_SPACE ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int y;
} Paddle;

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

void draw(Ball ball, Paddle player, Paddle ai) {
    char screen[HEIGHT][WIDTH + 1];
    memset(screen, EMPTY_SPACE, sizeof(screen));
    
    for (int i = 0; i < HEIGHT; i++) {
        screen[i][WIDTH] = '\0';
    }

    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (player.y + i < HEIGHT) {
            screen[player.y + i][0] = PADDLE_SYMBOL;
        }
    }
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (ai.y + i < HEIGHT) {
            screen[ai.y + i][WIDTH - 1] = PADDLE_SYMBOL;
        }
    }

    // Draw ball
    if (ball.y < HEIGHT && ball.y >= 0) {
        screen[ball.y][ball.x] = BALL_SYMBOL;
    }
    
    // Print the screen
    printf("\e[1;1H\e[2J"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

void update_ai(Ball ball, Paddle *ai) {
    if (ball.y < ai->y) {
        ai->y = (ai->y > 0) ? ai->y - 1 : 0;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y = (ai->y < HEIGHT - PADDLE_HEIGHT) ? ai->y + 1 : HEIGHT - PADDLE_HEIGHT;
    }
}

int main() {
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {HEIGHT / 2 - PADDLE_HEIGHT / 2};
    int ball_dir_x = 1; // Ball moving right
    int ball_dir_y = 1; // Ball moving down

    while (1) {
        if (kbhit()) {
            char c = getchar();
            if (c == 'q') break; // Quit game
            if (c == 'w' && player.y > 0) player.y--;
            if (c == 's' && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
        }

        // Update ball position
        ball.x += ball_dir_x;
        ball.y += ball_dir_y;

        // Ball collision with top or bottom
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ball_dir_y = -ball_dir_y;
        }

        // Ball collision with paddles
        if (ball.x == 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ball_dir_x = -ball_dir_x;
        }
        if (ball.x == WIDTH - 2 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ball_dir_x = -ball_dir_x;
        }

        // Reset if ball goes beyond paddles
        if (ball.x < 0 || ball.x >= WIDTH) {
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2;
        }

        update_ai(ball, &ai);
        draw(ball, player, ai);
        usleep(80000); // Control the speed of the game
    }

    return 0;
}