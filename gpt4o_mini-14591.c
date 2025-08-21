//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define PLAYER_SCORE_X 5
#define AI_SCORE_X 34

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Ball ball;
Paddle player, ai;
int playerScore = 0, aiScore = 0;

void setup() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    player.x = 1;
    player.y = (HEIGHT - PADDLE_HEIGHT) / 2;
    ai.x = WIDTH - 2;
    ai.y = (HEIGHT - PADDLE_HEIGHT) / 2;
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; ++i) printf("#");
    printf("\n");

    for (int i = 0; i < HEIGHT; ++i) {
        printf("#");
        for (int j = 0; j < WIDTH; ++j) {
            if (j == ball.x && i == ball.y) {
                printf("%c", BALL_CHAR);
            } else if (j == player.x && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else {
                printf(" ");
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; ++i) printf("#");
    printf("\nScore: Player %d - AI %d\n", playerScore, aiScore);
}

int kbhit() {
    struct termios oldt, newt;
    int Oldf; 
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt; 
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    Oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, Oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, Oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update() {
    static int ballVelocityX = 1, ballVelocityY = 1;

    if (ball.y <= 0 || ball.y >= HEIGHT - 1) ballVelocityY *= -1; // Bounce off top/bottom
    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ballVelocityX *= -1;
    }
    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ballVelocityX *= -1;
    }
    if (ball.x < 0) {
        aiScore++;
        setup();
    }
    if (ball.x >= WIDTH) {
        playerScore++;
        setup();
    }

    ball.x += ballVelocityX;
    ball.y += ballVelocityY;

    // Basic AI to follow the ball
    if (ai.y + PADDLE_HEIGHT / 2 < ball.y) {
        ai.y++;
    } else if (ai.y + PADDLE_HEIGHT / 2 > ball.y) {
        ai.y--;
    }

    if (ai.y < 0) ai.y = 0;
    if (ai.y > HEIGHT - PADDLE_HEIGHT) ai.y = HEIGHT - PADDLE_HEIGHT;
}

int main() {
    setup();
    while (1) {
        draw();
        update();
        if (kbhit()) {
            char c = getchar();
            if (c == 27) // Escape key
                break;
            if (c == 'w' && player.y > 0) player.y--;
            else if (c == 's' && player.y < HEIGHT - PADDLE_HEIGHT) player.y++;
        }
        usleep(100000); // Sleep for 100 ms
    }
    return 0;
}