//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_LENGTH 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Paddle player;
Paddle ai;
Ball ball;

void setup() {
    player.x = 1;
    player.y = HEIGHT / 2 - PADDLE_LENGTH / 2;

    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2 - PADDLE_LENGTH / 2;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
}

void draw() {
    system("clear");

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) {
                printf("#");
            }
            if (j == ball.x && i == ball.y) {
                printf("O");
            } else if (j == player.x && i >= player.y && i < player.y + PADDLE_LENGTH) {
                printf("|");
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_LENGTH) {
                printf("|");
            } else {
                printf(" ");
            }
            if (j == WIDTH - 1) {
                printf("#");
            }
        }
        printf("\n");
    }

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update_ai() {
    if (ball.y < ai.y) {
        ai.y -= BALL_SPEED;
    } else if (ball.y > ai.y + PADDLE_LENGTH - 1) {
        ai.y += BALL_SPEED;
    }

    // Keep AI paddle within bounds
    if (ai.y < 0) ai.y = 0;
    if (ai.y > HEIGHT - PADDLE_LENGTH) ai.y = HEIGHT - PADDLE_LENGTH;
}

void update_ball(int *ball_dx, int *ball_dy) {
    ball.x += *ball_dx;
    ball.y += *ball_dy;

    // Check for collision with paddles
    if (ball.x == player.x + 1 && 
        ball.y >= player.y && 
        ball.y < player.y + PADDLE_LENGTH) {
        *ball_dx = 1; // Bounce back
    }
    
    if (ball.x == ai.x - 1 && 
        ball.y >= ai.y && 
        ball.y < ai.y + PADDLE_LENGTH) {
        *ball_dx = -1; // Bounce back
    }

    // Check for wall collisions
    if (ball.y == 0 || ball.y == HEIGHT - 1) {
        *ball_dy *= -1; // Reverse vertical direction
    }

    // Check if the ball went out of bounds
    if (ball.x < 0 || ball.x >= WIDTH) {
        // Reset to center
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
    }
}

void input(char *command) {
    if (kbhit()) {
        *command = getchar();
    }
}

void process_input(char command) {
    if (command == 'w' && player.y > 0) {
        player.y--;
    }
    if (command == 's' && player.y < HEIGHT - PADDLE_LENGTH) {
        player.y++;
    }
}

int main() {
    setup();
    int ball_dx = 1, ball_dy = 1;
    char command = ' ';

    while (1) {
        draw();
        input(&command);
        process_input(command);
        update_ai();
        update_ball(&ball_dx, &ball_dy);
        usleep(50000);  // Slow down the game loop
    }

    return 0;
}