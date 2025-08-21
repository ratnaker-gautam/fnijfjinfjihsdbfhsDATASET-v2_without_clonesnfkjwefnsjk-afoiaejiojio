//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, dirX, dirY;
} Ball;

void clearScreen() {
    printf("\033[H\033[J");
}

void drawGame(Ball ball, Paddle player, Paddle opponent) {
    clearScreen();

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) {
                // Left wall
                printf("#");
            } else if (j == WIDTH-1) {
                // Right wall
                printf("#");
            } else if (i == ball.y && j == ball.x) {
                // Draw ball
                printf("O");
            } else if (i == player.y && j == player.x) {
                // Draw player paddle
                printf("|");
            } else if (i == opponent.y && j == opponent.x) {
                // Draw opponent paddle
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void updateAI(Ball *ball, Paddle *opponent) {
    // Simple AI: Move the opponent paddle towards the ball
    if (ball->y < opponent->y && opponent->y > 0) {
        opponent->y--;
    } else if (ball->y > opponent->y && opponent->y < HEIGHT - 1) {
        opponent->y++;
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int result;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    result = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(result >= 0) {
        return ch;
    }

    return 0;
}

int main() {
    Paddle player = {1, HEIGHT / 2};
    Paddle opponent = {WIDTH - 2, HEIGHT / 2};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};

    while (1) {
        // Update game logic
        ball.x += ball.dirX;
        ball.y += ball.dirY;

        // Ball collision with top and bottom
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ball.dirY *= -1;
        }

        // Ball collision with paddles
        if (ball.x == player.x && ball.y == player.y) {
            ball.dirX *= -1;
        } else if (ball.x == opponent.x && ball.y == opponent.y) {
            ball.dirX *= -1;
        }

        // Ball out of bounds
        if (ball.x <= 0 || ball.x >= WIDTH) {
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2;
        }

        // Update AI opponent
        updateAI(&ball, &opponent);

        // Draw game
        drawGame(ball, player, opponent);

        // Check for user input
        int input = kbhit();
        if (input == 'w' && player.y > 0) {
            player.y--;
        } else if (input == 's' && player.y < HEIGHT - 1) {
            player.y++;
        } else if (input == 'q') {
            break; // quit the game
        }

        usleep(100000); // Control game speed
    }

    return 0;
}