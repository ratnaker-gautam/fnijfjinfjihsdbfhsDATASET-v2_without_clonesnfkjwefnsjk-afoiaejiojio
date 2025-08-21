//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <ctype.h>
#include <sys/ioctl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int y;
} Paddle;

void setupTerminal() {
    struct termios newSettings, storedSettings;
    tcgetattr(STDIN_FILENO, &storedSettings);
    newSettings = storedSettings;
    newSettings.c_lflag &= ~ICANON; // Disable canonical mode
    newSettings.c_lflag &= ~ECHO;   // Disable echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
}

void resetTerminal(struct termios *settings) {
    tcsetattr(STDIN_FILENO, TCSANOW, settings);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    int ch;
    int oldf2;
    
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
    system("clear");
    for (int h = 0; h < HEIGHT; h++) {
        for (int w = 0; w < WIDTH; w++) {
            if (w == 0 || w == WIDTH - 1) {
                printf("#"); // Left and right walls
            } else if (h == 0 || h == HEIGHT - 1) {
                printf("-"); // Top and bottom walls
            } else if (w == 1 && h >= player.y && h < player.y + PADDLE_SIZE) {
                printf("|"); // Player paddle
            } else if (w == WIDTH - 2 && h >= ai.y && h < ai.y + PADDLE_SIZE) {
                printf("|"); // AI paddle
            } else if (w == ball.x && h == ball.y) {
                printf("O"); // Ball
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Use 'w' and 's' to move your paddle. Try to outscore the AI!\n");
}

void moveBall(Ball *ball, Paddle player, Paddle ai) {
    if (ball->dx > 0 && (ball->x == WIDTH - 3 && ball->y >= ai.y && ball->y < ai.y + PADDLE_SIZE)) {
        ball->dx = -BALL_SPEED; // Collision with AI paddle
    } else if (ball->dx < 0 && (ball->x == 2 && ball->y >= player.y && ball->y < player.y + PADDLE_SIZE)) {
        ball->dx = BALL_SPEED; // Collision with player paddle
    } else if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        // Reset ball position if it goes out of bounds
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
        ball->dx = (rand() % 2 == 0) ? BALL_SPEED : -BALL_SPEED;
        ball->dy = (rand() % 2 == 0) ? BALL_SPEED : -BALL_SPEED;
    }

    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->y <= 1 || ball->y >= HEIGHT - 2) {
        ball->dy *= -1; // Bounce off the top or bottom
    }
}

void moveAI(Ball ball, Paddle *ai) {
    if (ball.y > ai->y + PADDLE_SIZE - 1 && ai->y < HEIGHT - PADDLE_SIZE - 1) {
        ai->y++;
    } else if (ball.y < ai->y && ai->y > 1) {
        ai->y--;
    }
}

int main() {
    setupTerminal();
    struct termios oldSettings;
    tcgetattr(STDIN_FILENO, &oldSettings);

    Ball ball = {WIDTH / 2, HEIGHT / 2, BALL_SPEED, BALL_SPEED};
    Paddle player = {HEIGHT / 2 - PADDLE_SIZE / 2};
    Paddle ai = {HEIGHT / 2 - PADDLE_SIZE / 2};

    while (1) {
        draw(ball, player, ai);
        moveBall(&ball, player, ai);
        moveAI(ball, &ai);

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'w' && player.y > 1) {
                player.y--;
            } else if (ch == 's' && player.y < HEIGHT - PADDLE_SIZE - 1) {
                player.y++;
            } else if (ch == 'q') {
                break; // Exit on 'q'
            }
        }

        usleep(100000); // Control the speed of the game
    }

    resetTerminal(&oldSettings);
    return 0;
}