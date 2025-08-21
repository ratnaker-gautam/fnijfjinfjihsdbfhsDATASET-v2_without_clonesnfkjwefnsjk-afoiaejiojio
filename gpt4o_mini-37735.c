//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <math.h>
#include <time.h>

#define BOARD_WIDTH 30
#define BOARD_HEIGHT 20
#define PADDLE_WIDTH 7
#define NUM_BRICKS 24
#define BRICK_WIDTH 3
#define BRICK_HEIGHT 1
#define EMPTY ' '
#define PADDLE '='
#define BALL 'O'
#define BRICK '#'

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
    int width;
} Paddle;

char board[BOARD_HEIGHT][BOARD_WIDTH];
Ball ball;
Paddle paddle;
int bricks[NUM_BRICKS][2];
int num_bricks;
int running;

void init_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void draw_board() {
    system("clear");
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            putchar(board[i][j]);
        }
        putchar('\n');
    }
}

void place_bricks() {
    num_bricks = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 3; j++) {
            if (num_bricks < NUM_BRICKS) {
                bricks[num_bricks][0] = i * BRICK_WIDTH;
                bricks[num_bricks][1] = j * BRICK_HEIGHT;
                num_bricks++;
                board[j][i * BRICK_WIDTH] = BRICK;
                board[j][i * BRICK_WIDTH + 1] = BRICK;
                board[j][i * BRICK_WIDTH + 2] = BRICK;
            }
        }
    }
}

void init_game() {
    ball.x = BOARD_WIDTH / 2;
    ball.y = BOARD_HEIGHT - 2;
    paddle.x = BOARD_WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = BOARD_HEIGHT - 1;
    paddle.width = PADDLE_WIDTH;
    running = 1;
}

void update_ball(int *dx, int *dy) {
    int new_x = ball.x + *dx;
    int new_y = ball.y + *dy;

    if (new_x <= 0 || new_x >= BOARD_WIDTH - 1) {
        *dx = -(*dx); // Bounce off left/right wall
    }
    if (new_y <= 0) {
        *dy = -(*dy); // Bounce off top wall
    }
    if (new_y >= BOARD_HEIGHT - 1) {
        running = 0; // Ball fell below paddle
        return;
    }

    ball.x += *dx;
    ball.y += *dy;

    if (new_y == paddle.y && new_x >= paddle.x && new_x < paddle.x + paddle.width) {
        *dy = -(*dy); // Bounce off paddle
    }

    for (int i = 0; i < num_bricks; i++) {
        if (new_x >= bricks[i][0] && new_x < bricks[i][0] + BRICK_WIDTH &&
            new_y == bricks[i][1]) {
            *dy = -(*dy); // Bounce off brick
            board[bricks[i][1]][bricks[i][0]] = EMPTY;
            board[bricks[i][1]][bricks[i][0] + 1] = EMPTY;
            board[bricks[i][1]][bricks[i][0] + 2] = EMPTY;
            bricks[i][0] = -1; // Mark as destroyed
        }
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1; // Character available
    }
    return 0; // No character
}

void update_paddle() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && paddle.x > 0) {
            paddle.x--; // Move left
        } 
        else if (c == 'd' && paddle.x < BOARD_WIDTH - PADDLE_WIDTH) {
            paddle.x++; // Move right
        }
    }
}

void game_loop() {
    int dx = 1, dy = -1; // Initial ball direction
    while (running) {
        update_ball(&dx, &dy);
        update_paddle();
        draw_board();
        usleep(100000); // Control game speed
    }
}

int main() {
    init_board();
    place_bricks();
    init_game();
    game_loop();
    printf("Game Over! Your score: %d\n", (NUM_BRICKS - num_bricks));
    return 0;
}