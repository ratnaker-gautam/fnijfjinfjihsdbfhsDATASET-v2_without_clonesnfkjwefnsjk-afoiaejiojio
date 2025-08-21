//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 8
#define NUM_BLOCKS 20

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int alive;
} Block;

typedef struct {
    Point pos;
} Paddle;

typedef struct {
    Point pos;
    Point dir;
} Ball;

void init_blocks(Block blocks[], int num_blocks) {
    for (int i = 0; i < num_blocks; i++) {
        blocks[i].pos.x = i % 10 * 4 + 2;
        blocks[i].pos.y = i / 10 + 2;
        blocks[i].alive = 1;
    }
}

void init_game(Paddle *paddle, Ball *ball) {
    paddle->pos.x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle->pos.y = HEIGHT - 1;
    
    ball->pos.x = WIDTH / 2;
    ball->pos.y = HEIGHT - 2;
    ball->dir.x = 1; // Move right
    ball->dir.y = -1; // Move up
}

void draw_board(Block blocks[], int num_blocks, Paddle *paddle, Ball *ball) {
    system("clear");
    
    // Draw top border
    for (int x = 0; x < WIDTH + 2; x++) printf("#");
    printf("\n");
    
    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (y == paddle->pos.y && x >= paddle->pos.x && x < paddle->pos.x + PADDLE_WIDTH) {
                printf("=");
            } else if (ball->pos.y == y && ball->pos.x == x) {
                printf("o");
            } else {
                int found = 0;
                for (int i = 0; i < num_blocks; i++) {
                    if (blocks[i].alive && blocks[i].pos.x == x && blocks[i].pos.y == y) {
                        printf("X");
                        found = 1;
                        break;
                    }
                }
                if (!found) printf(" ");
            }
        }
        printf("#\n");
    }
    
    // Draw bottom border
    for (int x = 0; x < WIDTH + 2; x++) printf("#");
    printf("\n");
}

int kbhit(void) {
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
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void update_game(Paddle *paddle, Ball *ball, Block blocks[], int num_blocks) {
    ball->pos.x += ball->dir.x;
    ball->pos.y += ball->dir.y;
    
    // Collision with walls
    if (ball->pos.x <= 0 || ball->pos.x >= WIDTH - 1) ball->dir.x *= -1; // Bounce off left/right
    if (ball->pos.y <= 0) ball->dir.y *= -1; // Bounce off top

    // Collision with paddle
    if (ball->pos.y == paddle->pos.y && ball->pos.x >= paddle->pos.x && ball->pos.x < paddle->pos.x + PADDLE_WIDTH) {
        ball->dir.y *= -1; // Bounce off paddle
    }

    // Collision with blocks
    for (int i = 0; i < num_blocks; i++) {
        if (blocks[i].alive && blocks[i].pos.x == ball->pos.x && blocks[i].pos.y == ball->pos.y) {
            blocks[i].alive = 0;
            ball->dir.y *= -1; // Bounce off the block
            break;
        }
    }
}

int main() {
    Paddle paddle;
    Ball ball;
    Block blocks[NUM_BLOCKS];
    
    init_blocks(blocks, NUM_BLOCKS);
    init_game(&paddle, &ball);
    
    while (1) {
        draw_board(blocks, NUM_BLOCKS, &paddle, &ball);
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && paddle.pos.x > 0) paddle.pos.x--; // Move left
            if (ch == 'd' && paddle.pos.x < WIDTH - PADDLE_WIDTH) paddle.pos.x++; // Move right
            if (ch == 'q') break; // Quit game
        }
        
        update_game(&paddle, &ball, blocks, NUM_BLOCKS);
        usleep(100000); // Control game speed
    }
    
    return 0;
}