//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define EMPTY_SPACE ' '

typedef struct {
    int x, y;     // Ball position
    int dir_x, dir_y; // Ball direction
} Ball;

typedef struct {
    int y; // Paddle position
} Paddle;

void init_ball(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dir_x = 1; // Moving right
    ball->dir_y = 1; // Moving down
}

void init_paddle(Paddle *paddle) {
    paddle->y = (HEIGHT - PADDLE_HEIGHT) / 2;
}

void clear_screen() {
    printf("\033[H\033[J");
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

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

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    clear_screen();

    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (j == ball->x && i == ball->y) {
                printf("%c", BALL_SYMBOL);
            } else if (j == 0 && i >= player->y && i < player->y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_SYMBOL);
            } else if (j == WIDTH - 1 && i >= ai->y && i < ai->y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_SYMBOL);
            } else {
                printf("%c", EMPTY_SPACE);
            }
        }
        printf("\n");
    }
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dir_x;
    ball->y += ball->dir_y;

    // Collision with top and bottom walls
    if(ball->y <= 0 || ball->y >= HEIGHT - 1) {
        ball->dir_y *= -1; // Change direction
    }

    // Collision with paddles
    if(ball->x == 0 && ball->y >= player->y && ball->y < player->y + PADDLE_HEIGHT) {
        ball->dir_x = 1; // Bounce back
    } else if(ball->x == WIDTH - 1 && ball->y >= ai->y && ball->y < ai->y + PADDLE_HEIGHT) {
        ball->dir_x = -1; // Bounce back
    }

    // Reset ball if out of bounds
    if(ball->x < 0 || ball->x > WIDTH) {
        init_ball(ball);
    }
}

void ai_move(Ball *ball, Paddle *ai) {
    if(ball->y < ai->y) {
        ai->y -= 1; // Move up
    } else if(ball->y >= ai->y + PADDLE_HEIGHT) {
        ai->y += 1; // Move down
    }

    // Keep AI paddle within bounds
    if(ai->y < 0) ai->y = 0;
    if(ai->y > HEIGHT - PADDLE_HEIGHT) ai->y = HEIGHT - PADDLE_HEIGHT;
}

int main() {
    Ball ball;
    Paddle player, ai;

    init_ball(&ball);
    init_paddle(&player);
    init_paddle(&ai);

    while(1) {
        draw(&ball, &player, &ai);
        
        if(kbhit()) {
            char c = getchar();
            if(c == 'w' && player.y > 0) player.y -= 1; // Move paddle up
            if(c == 's' && player.y < HEIGHT - PADDLE_HEIGHT) player.y += 1; // Move paddle down
        }

        update_ball(&ball, &player, &ai);
        ai_move(&ball, &ai);

        usleep(100000); // Control game speed
    }

    return 0;
}