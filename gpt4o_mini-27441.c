//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 5
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int y; // y-position of the paddle
} Paddle;

void clearScreen() {
    printf("\033[H\033[J");
}

void setupTerminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

void resetTerminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int old_flags;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int res = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return (res > 0) ? ch : 0;
}

void drawGame(Ball ball, Paddle player, Paddle ai) {
    clearScreen();

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) {
                // Draw the player's paddle
                if (i >= player.y && i < player.y + PADDLE_HEIGHT) {
                    printf("%c", PADDLE_CHAR);
                } else {
                    printf("%c", EMPTY_CHAR);
                }
            } else if (j == WIDTH - 1) {
                // Draw the AI's paddle
                if (i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                    printf("%c", PADDLE_CHAR);
                } else {
                    printf("%c", EMPTY_CHAR);
                }
            } else if (j == ball.x) {
                printf("%c", BALL_CHAR);
            } else {
                printf("%c", EMPTY_CHAR);
            }
        }
        printf("\n");
    }
}

void updateAiPaddle(Ball ball, Paddle *ai) {
    if (ball.y < ai->y) {
        ai->y -= 1;
    } else if (ball.y > ai->y + PADDLE_HEIGHT - 1) {
        ai->y += 1;
    }

    // Keep AI paddle within bounds
    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - PADDLE_HEIGHT) ai->y = HEIGHT - PADDLE_HEIGHT;
}

int main() {
    setupTerminal();
    srand(time(NULL));

    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {HEIGHT / 2 - PADDLE_HEIGHT / 2};

    int ballDirectionX = 1; // Ball moves to the right
    int ballDirectionY = 1; // Ball moves downward

    while (1) {
        drawGame(ball, player, ai);

        // Check for user input
        int key = kbhit();
        if (key) {
            if (key == 'w' && player.y > 0) {
                player.y -= 1; // Move paddle up
            } else if (key == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
                player.y += 1; // Move paddle down
            } else if (key == 'q') {
                break; // Quit game
            }
        }

        // Update ball position
        ball.x += ballDirectionX;
        ball.y += ballDirectionY;

        // Collision with top and bottom walls
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ballDirectionY *= -1; // Reverse direction
        }

        // Paddle collisions
        if (ball.x == 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            ballDirectionX *= -1; // Reverse direction
        }
        if (ball.x == WIDTH - 2 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
            ballDirectionX *= -1; // Reverse direction
        }

        // Update AI paddle
        updateAiPaddle(ball, &ai);

        usleep(100000);
    }

    resetTerminal();
    printf("Game Over!\n");
    return 0;
}