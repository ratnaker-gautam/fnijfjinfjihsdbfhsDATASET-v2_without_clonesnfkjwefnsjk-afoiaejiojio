//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multiplayer
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL_TIMEOUT 100000 // Adjust to change difficulty

typedef struct {
    int x, y; // Position of the paddle
} Paddle;

typedef struct {
    int x, y; // Position of the ball
    int dir_x, dir_y; // Direction of the ball
} Ball;

void init_game(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 1;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    
    ai->x = WIDTH - 2;
    ai->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dir_x = 1; // Ball moving to the right
    ball->dir_y = 1; // Ball moving down
}

void draw_game(Paddle player, Paddle ai, Ball ball) {
    system("clear"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0 || j == WIDTH - 1) {
                printf("#"); // Walls
            } else if (j == player.x && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                printf("|"); // Player paddle
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                printf("|"); // AI paddle
            } else if (j == ball.x && i == ball.y) {
                printf("O"); // Ball
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON; // Disable buffered I/O
    newt.c_lflag &= ~ECHO;   // Disable echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_ai(Ball ball, Paddle *ai) {
    if (ball.y < ai->y) {
        ai->y--;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y++;
    }

    // Keep the AI paddle within bounds
    if (ai->y < 1) ai->y = 1;
    if (ai->y > HEIGHT - PADDLE_HEIGHT - 1) ai->y = HEIGHT - PADDLE_HEIGHT - 1;
}

void update_ball(Ball *ball, Paddle player, Paddle ai) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    // Ball collision with top/bottom
    if (ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y *= -1; // Reverse direction
    }

    // Ball collision with paddles
    if (ball->x == player.x && ball->y >= player.y && ball->y < player.y + PADDLE_HEIGHT) {
        ball->dir_x = 1; // Ball hits player paddle
    } else if (ball->x == ai.x && ball->y >= ai.y && ball->y < ai.y + PADDLE_HEIGHT) {
        ball->dir_x = -1; // Ball hits AI paddle
    }

    // Ball reset if it goes off screen
    if (ball->x < 0 || ball->x > WIDTH - 1) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dir_x *= -1; // Reset ball direction
    }
}

int main() {
    Paddle player, ai;
    Ball ball;
    init_game(&player, &ai, &ball);

    while (1) {
        draw_game(player, ai, ball);
        usleep(BALL_TIMEOUT);

        if (kbhit()) {
            int ch = getch();
            if (ch == 'w' && player.y > 1) player.y--; // Move up
            if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT - 1) player.y++; // Move down
            if (ch == 'q') break; // Exit game
        }

        move_ai(ball, &ai);
        update_ball(&ball, player, ai);
    }

    return 0;
}

// Helper function to check if a key has been pressed
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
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