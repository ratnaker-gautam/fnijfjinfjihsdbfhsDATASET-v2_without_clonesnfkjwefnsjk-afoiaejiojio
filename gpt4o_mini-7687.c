//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'

int ball_x, ball_y;
int ball_dx, ball_dy;
int paddle_y;
int ai_paddle_y;
int score_player, score_ai;

void init_game() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = 1; // Ball moves to the right
    ball_dy = 1; // Ball moves down
    paddle_y = HEIGHT / 2 - PADDLE_HEIGHT / 2; // Center the player paddle
    ai_paddle_y = HEIGHT / 2 - PADDLE_HEIGHT / 2; // Center the AI paddle
    score_player = 0;
    score_ai = 0;
}

void render() {
    system("clear");
    // Draw scores
    printf("Player: %d  AI: %d\n", score_player, score_ai);
    
    // Draw game area
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) {
                if (i >= paddle_y && i < paddle_y + PADDLE_HEIGHT) {
                    putchar(PADDLE_SYMBOL);
                } else if (i >= ai_paddle_y && i < ai_paddle_y + PADDLE_HEIGHT) {
                    putchar(PADDLE_SYMBOL);
                } else {
                    putchar(' ');
                }
            } else if (j == ball_x && i == ball_y) {
                putchar(BALL_SYMBOL);
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
}

void update_ai() {
    if (ai_paddle_y < ball_y - 1) {
        ai_paddle_y++;
    } else if (ai_paddle_y > ball_y - PADDLE_HEIGHT) {
        ai_paddle_y--;
    }
}

void update_game() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with top/bottom
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dy = -ball_dy;
    }

    // Ball collision with paddles
    if (ball_x == 0) { // Player's side
        if (ball_y >= paddle_y && ball_y < paddle_y + PADDLE_HEIGHT) {
            ball_dx = -ball_dx;
        } else {
            score_ai++;
            init_game();
        }
    } else if (ball_x >= WIDTH - 1) { // AI's side
        if (ball_y >= ai_paddle_y && ball_y < ai_paddle_y + PADDLE_HEIGHT) {
            ball_dx = -ball_dx;
        } else {
            score_player++;
            init_game();
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void exit_game(int signum) {
    printf("\nExiting the game.\n");
    exit(0);
}

int main() {
    signal(SIGINT, exit_game);
    init_game();
    
    while (1) {
        render();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'w' && paddle_y > 0) {
                paddle_y--;
            } else if (ch == 's' && paddle_y < HEIGHT - PADDLE_HEIGHT) {
                paddle_y++;
            }
        }
        update_ai();
        update_game();
        usleep(100000); // Sleep for a short duration to control the game speed
    }
    
    return 0;
}