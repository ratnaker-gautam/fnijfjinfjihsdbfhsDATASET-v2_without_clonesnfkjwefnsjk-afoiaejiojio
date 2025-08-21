//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_BRICKS 8
#define BRICK_WIDTH 5
#define PADDLE_WIDTH 7
#define PADDLE_HEIGHT 1
#define BALL_CHAR 'O'
#define BRICK_CHAR '#'
#define PADDLE_CHAR '='
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int is_active;
} Brick;

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_game(Ball ball, Paddle paddle, Brick bricks[]) {
    clear_screen();
    
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(i == ball.y && j == ball.x) {
                printf("%c", BALL_CHAR);
            } else if(i == paddle.y && j >= paddle.x && j < paddle.x + PADDLE_WIDTH) {
                printf("%c", PADDLE_CHAR);
            } else {
                int is_brick_found = 0;
                for(int k = 0; k < NUM_BRICKS; k++) {
                    if(bricks[k].is_active && i == bricks[k].y && j >= bricks[k].x && j < bricks[k].x + BRICK_WIDTH) {
                        printf("%c", BRICK_CHAR);
                        is_brick_found = 1;
                        break;
                    }
                }
                if(!is_brick_found) {
                    printf("%c", EMPTY_CHAR);
                }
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

void setup_bricks(Brick bricks[]) {
    for(int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = (i % 5) * BRICK_WIDTH;
        bricks[i].y = (i / 5) * 2;
        bricks[i].is_active = 1;
    }
}

void update_ball(Ball *ball, Paddle paddle, Brick bricks[]) {
    static int dx = 1, dy = -1;

    ball->x += dx;
    ball->y += dy;

    // Check wall collisions
    if(ball->x <= 0 || ball->x >= WIDTH - 1) {
        dx = -dx;
    }
    if(ball->y <= 0) {
        dy = -dy;
    }
    
    // Check paddle collision
    if(ball->y == paddle.y - 1 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        dy = -dy;
    }
    
    // Check brick collisions
    for(int k = 0; k < NUM_BRICKS; k++) {
        if(bricks[k].is_active && ball->y == bricks[k].y + 1 && ball->x >= bricks[k].x && ball->x < bricks[k].x + BRICK_WIDTH) {
            dy = -dy;
            bricks[k].is_active = 0;
            break;
        }
    }
}

int main() {
    Ball ball = {WIDTH / 2, HEIGHT - 3};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    Brick bricks[NUM_BRICKS];
    
    setup_bricks(bricks);
    
    while(1) {
        draw_game(ball, paddle, bricks);
        
        if(kbhit()) {
            char ch = getchar();
            if(ch == 'a' && paddle.x > 0) {
                paddle.x--;
            } else if(ch == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) {
                paddle.x++;
            }
        }
        
        update_ball(&ball, paddle, bricks);
        usleep(100000);
    }

    return 0;
}