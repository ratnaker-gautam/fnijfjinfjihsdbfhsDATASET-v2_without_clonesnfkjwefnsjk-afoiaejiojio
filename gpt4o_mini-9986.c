//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <string.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_HEIGHT 5
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define AI_PADDLE_CHAR '#'
#define EMPTY ' '

typedef struct {
    int x, y;
    int dx, dy; // direction
} Ball;

typedef struct {
    int x, y;
} Paddle;

Ball ball;
Paddle player, ai;

void init() {
    system("clear");
    player.x = 1;
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;
}

void draw() {
    char screen[HEIGHT][WIDTH + 1];

    // Clear screen
    for(int h = 0; h < HEIGHT; h++) {
        for(int w = 0; w < WIDTH; w++) {
            screen[h][w] = EMPTY;
        }
        screen[h][WIDTH] = '\0'; // Null terminate for printf
    }

    // Draw player paddle
    for(int h = 0; h < PADDLE_HEIGHT; h++) {
        if(player.y + h < HEIGHT) {
            screen[player.y + h][player.x] = PADDLE_CHAR;
        }
    }

    // Draw AI paddle
    for(int h = 0; h < PADDLE_HEIGHT; h++) {
        if(ai.y + h < HEIGHT) {
            screen[ai.y + h][ai.x] = AI_PADDLE_CHAR;
        }
    }

    // Draw ball
    if(ball.y < HEIGHT && ball.y >= 0) {
        screen[ball.y][ball.x] = BALL_CHAR;
    }

    // Print screen
    for(int h = 0; h < HEIGHT; h++) {
        printf("%s\n", screen[h]);
    }
}

void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Bounce off top and bottom walls
    if(ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dy = -ball.dy;
    }

    // Bounce off paddles
    if((ball.x == player.x && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) ||
       (ball.x == ai.x && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT)) {
        ball.dx = -ball.dx;
    }

    // Reset ball if it goes out of bounds
    if(ball.x < 0 || ball.x >= WIDTH) {
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
    }
}

void update_ai() {
    if(ball.y < ai.y) {
        ai.y--;
    } else if(ball.y > ai.y + PADDLE_HEIGHT - 1) {
        ai.y++;
    }

    // Keep AI paddle within bounds
    if(ai.y < 0) {
        ai.y = 0;
    } else if(ai.y > HEIGHT - PADDLE_HEIGHT) {
        ai.y = HEIGHT - PADDLE_HEIGHT;
    }
}

int get_key_press() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_player() {
    int key = get_key_press();
    if(key == 'w' && player.y > 0) {
        player.y--;
    } else if(key == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
        player.y++;
    }
}

void game_loop() {
    while(1) {
        sleep(1 / 30.0); // ~30 FPS
        move_player();
        update_ai();
        update_ball();
        draw();
    }
}

int main() {
    init();
    game_loop();
    return 0;
}