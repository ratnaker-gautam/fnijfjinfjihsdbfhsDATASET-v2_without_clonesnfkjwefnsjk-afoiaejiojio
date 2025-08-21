//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '#'
#define AI_PADDLE_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y; // Top-left corner of the paddle
} Paddle;

Ball ball;
Paddle player, ai;
int ball_dir_x = 1, ball_dir_y = 1; // Direction of the ball
int score_player = 0, score_ai = 0;

void setup() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    player.x = 1;
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw() {
    char screen[HEIGHT][WIDTH + 1]; // +1 for null terminator
    memset(screen, ' ', sizeof(screen));

    // Draw player paddle
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (player.y + i >= 0 && player.y + i < HEIGHT) {
            screen[player.y + i][player.x] = PADDLE_CHAR;
        }
    }

    // Draw AI paddle
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (ai.y + i >= 0 && ai.y + i < HEIGHT) {
            screen[ai.y + i][ai.x] = PADDLE_CHAR;
        }
    }

    // Draw ball
    if (ball.y >= 0 && ball.y < HEIGHT && ball.x >= 0 && ball.x < WIDTH) {
        screen[ball.y][ball.x] = BALL_CHAR;
    }

    // Print the screen
    printf("\033[H\033[J"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        screen[i][WIDTH] = '\0'; // Null-terminate the row
        printf("%s\n", screen[i]);
    }
    printf("Score: Player %d - %d AI\n", score_player, score_ai);
}

void update_ball() {
    ball.x += ball_dir_x;
    ball.y += ball_dir_y;

    // Ball bounces off the top and bottom
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball_dir_y *= -1; // Reverse Y direction
    }

    // Ball interacts with paddles
    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ball_dir_x *= -1; // Reverse X direction
    }
    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ball_dir_x *= -1; // Reverse X direction
    }

    // Ball goes off the left side
    if (ball.x < 0) {
        score_ai++;
        setup(); // Reset ball and paddles
    }

    // Ball goes off the right side
    if (ball.x >= WIDTH) {
        score_player++;
        setup(); // Reset ball and paddles
    }
}

void update_ai() {
    if (ball.y < ai.y) {
        ai.y -= AI_PADDLE_SPEED; // Move AI paddle up
        if (ai.y < 0) ai.y = 0; // Prevent going out of bounds
    }
    if (ball.y > ai.y + PADDLE_HEIGHT - 1) {
        ai.y += AI_PADDLE_SPEED; // Move AI paddle down
        if (ai.y > HEIGHT - PADDLE_HEIGHT) ai.y = HEIGHT - PADDLE_HEIGHT; // Prevent going out of bounds
    }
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

void process_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'w' && player.y > 0) {
            player.y--; // Move paddle up
        }
        if (c == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
            player.y++; // Move paddle down
        }
    }
}

int main() {
    setup();
    while (1) {
        draw();
        process_input();
        update_ball();
        update_ai();
        usleep(50000); // Control game speed
    }
    return 0;
}