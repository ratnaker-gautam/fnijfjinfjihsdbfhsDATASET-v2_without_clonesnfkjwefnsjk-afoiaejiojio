//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE '#'
#define BALL 'O'
#define EMPTY ' '

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

Paddle player;
Paddle ai;
Ball ball;
int score_player = 0;
int score_ai = 0;
int keep_running = 1;

// Function to set terminal to raw mode
void set_raw_mode() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

// Function to reset terminal
void reset_terminal() {
    struct termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    oldt.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}

// Function to get character input without waiting for Enter
int getch() {
    int ch;
    if (read(STDIN_FILENO, &ch, 1) < 0) {
        return -1;  // Error reading
    }
    return ch;
}

// Clear the screen
void clear_screen() {
    printf("\033[H\033[J");
}

// Draw the game screen
void draw() {
    clear_screen();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) {
                printf("%c", PADDLE);
            } else if (y == ai.y && x == ai.x) {
                printf("%c", PADDLE);
            } else if (y == ball.y && x == ball.x) {
                printf("%c", BALL);
            } else {
                printf("%c", EMPTY);
            }
        }
        printf("\n");
    }
    printf("Player Score: %d  AI Score: %d\n", score_player, score_ai);
}

// Update paddle and ball positions
void update() {
    // Move ball
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Ball collision with top/bottom walls
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dy *= -1;  // Reverse direction
    }

    // Ball collision with player paddle
    if (ball.x == player.x + 1 && ball.y == player.y) {
        ball.dx = 1;  // Move ball to the right
    }

    // Ball collision with AI paddle
    if (ball.x == ai.x - 1 && ball.y == ai.y) {
        ball.dx = -1;  // Move ball to the left
    }

    // Ball out of bounds - update scores
    if (ball.x < 0) {
        score_ai++;
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
        ball.dx = -1;
        ball.dy = rand() % 2 == 0 ? 1 : -1;  // Random vertical direction
    } else if (ball.x >= WIDTH) {
        score_player++;
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
        ball.dx = 1;
        ball.dy = rand() % 2 == 0 ? 1 : -1;  // Random vertical direction
    }

    // AI Movement
    if (ball.y < ai.y) {
        ai.y--;  // Move up
    } else if (ball.y > ai.y) {
        ai.y++;  // Move down
    }
}

// Handles termination signal
void signal_handler(int signum) {
    keep_running = 0;
    reset_terminal();
}

// Main game loop
int main() {
    srand(time(NULL));
    signal(SIGINT, signal_handler);

    player.x = 1;
    player.y = HEIGHT / 2;
    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = rand() % 2 == 0 ? 1 : -1; // Random initial vertical direction

    set_raw_mode();

    while (keep_running) {
        draw();
        update();
        usleep(100000);  // Delay for game speed

        // Handle player input
        if (getc(stdin) == 'q') {
            break;  // Quit on 'q'
        }

        // Move player paddle up and down
        if ((player.y > 0 && getch() == 'w')) {
            player.y--;  // Move up
        } else if ((player.y < HEIGHT - 1 && getch() == 's')) {
            player.y++;  // Move down
        }
    }

    reset_terminal();
    return 0;
}