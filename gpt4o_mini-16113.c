//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1
#define AI_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int height;
} Paddle;

Ball ball;
Paddle player, ai;
int ball_dx = BALL_SPEED, ball_dy = BALL_SPEED;

void setup() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;

    player.x = 1;
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    player.height = PADDLE_HEIGHT;

    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai.height = PADDLE_HEIGHT;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT + 2; i++) {
        for (int j = 0; j < WIDTH + 2; j++) {
            if (i == 0 || i == HEIGHT + 1) {
                printf("-");
            } else if (j == 0 || j == WIDTH + 1) {
                printf("|");
            } else if (j == ball.x && i == ball.y) {
                printf("O");
            } else if (j == player.x && i >= player.y && i < player.y + player.height) {
                printf("#");
            } else if (j == ai.x && i >= ai.y && i < ai.y + ai.height) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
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

void update() {
    ball.x += ball_dx;
    ball.y += ball_dy;

    // Ball collision with top and bottom walls
    if (ball.y <= 1 || ball.y >= HEIGHT) {
        ball_dy *= -1;
    }

    // Ball collision with paddles
    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + player.height) {
        ball_dx *= -1; // Reflect ball to the right
    }
    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + ai.height) {
        ball_dx *= -1; // Reflect ball to the left
    }

    // Ball out of bounds
    if (ball.x <= 0 || ball.x >= WIDTH) {
        setup(); // Reset game
    }

    // AI paddle movement
    if (ball.y < ai.y) {
        ai.y -= AI_SPEED;
    }
    if (ball.y > ai.y + ai.height - 1) {
        ai.y += AI_SPEED;
    }

    // Prevent AI paddle from moving out of bounds
    if (ai.y < 1) ai.y = 1;
    if (ai.y + ai.height > HEIGHT) ai.y = HEIGHT - ai.height;
}

void move_player(int direction) {
    player.y += direction;
    // Prevent player paddle from moving out of bounds
    if (player.y < 1) player.y = 1;
    if (player.y + player.height > HEIGHT) player.y = HEIGHT - player.height;
}

int main() {
    setup();

    while (1) {
        draw();
        usleep(100000); // Control the game speed

        if (kbhit()) {
            char ch = getchar();
            if (ch == 'w') {
                move_player(-1); // Move up
            } else if (ch == 's') {
                move_player(1); // Move down
            } else if (ch == 'q') {
                break; // Quit
            }
        }
        
        update();
    }
    return 0;
}