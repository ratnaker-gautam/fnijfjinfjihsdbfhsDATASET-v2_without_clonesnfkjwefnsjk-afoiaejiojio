//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 3
#define PADDLE_HEIGHT 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '='

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
    int score;
} Paddle;

Paddle player;
Paddle ai;
Ball ball;
int ball_vel_x = 1;
int ball_vel_y = 1;
int game_over = 0;

void setup() {
    player.x = 1;
    player.y = HEIGHT / 2;
    player.score = 0;
    
    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2;
    ai.score = 0;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
}

void clear_screen() {
    printf("\033[H\033[J");
}

void draw() {
    clear_screen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == player.x && i >= player.y && i < player.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_SYMBOL);
            } else if (j == ai.x && i >= ai.y && i < ai.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_SYMBOL);
            } else if (j == ball.x && i == ball.y) {
                printf("%c", BALL_SYMBOL);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Player Score: %d  |  AI Score: %d\n", player.score, ai.score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
  
    int c = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
  
    if(c != EOF)
    {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update_ai() {
    if (ball.y < ai.y) {
        ai.y -= 1;
    } else if (ball.y > ai.y + PADDLE_HEIGHT - 1) {
        ai.y += 1;
    }

    if (ai.y < 0) ai.y = 0;
    if (ai.y > HEIGHT - PADDLE_HEIGHT) ai.y = HEIGHT - PADDLE_HEIGHT;
}

void update_ball() {
    ball.x += ball_vel_x;
    ball.y += ball_vel_y;

    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball_vel_y = -ball_vel_y; // Reverse Y direction
    }

    if (ball.x <= player.x + PADDLE_WIDTH && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ball_vel_x = -ball_vel_x; // Reverse X direction for player paddle
    } else if (ball.x >= ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ball_vel_x = -ball_vel_x; // Reverse X direction for AI paddle
    } else if (ball.x < 0) {
        ai.score++;
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
    } else if (ball.x >= WIDTH) {
        player.score++;
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
    }
}

void input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'w' && player.y > 0) {
            player.y -= 1;
        } else if (c == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
            player.y += 1;
        } else if (c == 'q') {
            game_over = 1; // Quit the game
        }
    }
}

int main() {
    setup();

    while (!game_over) {
        draw();
        input();
        update_ai();
        update_ball();
        usleep(100000); // Sleep for 100ms for the next frame
    }

    printf("Game Over! Final Score: Player %d - AI %d\n", player.score, ai.score);
    return 0;
}