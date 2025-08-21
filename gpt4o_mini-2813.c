//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define AI_OFFSET 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Ball ball;
Paddle player, ai;
int ball_dir_x, ball_dir_y;

void initialize() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball_dir_x = 1; // Moving right
    ball_dir_y = 1; // Moving down

    player.x = 1; // Player's paddle is on the left side
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ai.x = WIDTH - 2; // AI paddle is on the right side
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int j = 0; j < HEIGHT; j++) {
        for (int i = 0; i < WIDTH; i++) {
            if (i == 0 || i == WIDTH - 1) {
                printf("#"); // Wall
            } else if (i == player.x && j >= player.y && j < player.y + PADDLE_HEIGHT) {
                printf("|"); // Player's paddle
            } else if (i == ai.x && j >= ai.y && j < ai.y + PADDLE_HEIGHT) {
                printf("|"); // AI's paddle
            } else if (i == ball.x && j == ball.y) {
                printf("O"); // Ball
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_ai() {
    if (ball.y < ai.y) {
        ai.y--;
    } else if (ball.y > ai.y + PADDLE_HEIGHT - 1) {
        ai.y++;
    }
}

void update() {
    ball.x += ball_dir_x;
    ball.y += ball_dir_y;

    // Ball collision with top and bottom
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball_dir_y *= -1;
    }

    // Ball collision with paddles
    if (ball.x == player.x && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ball_dir_x *= -1; // Reflect ball on player paddle
    }
    if (ball.x == ai.x && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ball_dir_x *= -1; // Reflect ball on AI paddle
    }

    // Ball goes out of bounds (score)
    if (ball.x < 0 || ball.x > WIDTH - 1) {
        initialize(); // Reset game
    }
}

void move_player(int direction) {
    if (direction == -1 && player.y > 0) {
        player.y--; // Move up
    } else if (direction == 1 && player.y < HEIGHT - PADDLE_HEIGHT) {
        player.y++; // Move down
    }
}

int main() {
    initialize();
    signal(SIGINT, SIG_DFL); // Handle Ctrl+C

    while (1) {
        draw();
        usleep(100000); // Control speed

        if (kbhit()) {
            char c = getchar();
            if (c == 'w') move_player(-1);
            if (c == 's') move_player(1);
            if (c == 'q') break; // Quit on 'q'
        }

        update_ai(); // AI opponent movement
        update(); // Update ball position and check for collisions
    }

    return 0;
}