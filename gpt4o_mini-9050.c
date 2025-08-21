//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char screen[HEIGHT][WIDTH + 1];
int bricks[BRICK_ROWS][BRICK_COLS] = { 
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

struct termios original_tio;

void setup_terminal() {
    struct termios new_tio;
    tcgetattr(STDIN_FILENO, &original_tio);
    new_tio = original_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
}

void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_tio);
}

int kbhit() {
    struct termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    struct termios newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void clear_screen() {
    printf("\e[1;1H\e[2J");
}

void draw_screen(Ball ball, Paddle paddle) {
    memset(screen, ' ', sizeof(screen)); 
    screen[HEIGHT - 1][0] = '\0'; // Null terminate for printing

    // Draw paddle
    for(int i = 0; i < PADDLE_WIDTH; i++) {
        if (paddle.x + i >= 0 && paddle.x + i < WIDTH) {
            screen[HEIGHT - 1][paddle.x + i] = '=';
        }
    }

    // Draw ball
    if (ball.y >= 0 && ball.y < HEIGHT) {
        screen[ball.y][ball.x] = 'O';
    }

    // Draw bricks
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (bricks[r][c]) {
                screen[r][c * 5] = '#';
            }
        }
    }

    clear_screen();
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
}

int collision_detection(Ball *ball, Paddle *paddle) {
    if (ball->y == HEIGHT - 2 && ball->x >= paddle->x && ball->x < paddle->x + PADDLE_WIDTH) {
        ball->dy = -ball->dy;
        return 1; // Bounce
    }
    return 0; // No bounce
}

void update_ball(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x >= WIDTH) {
        ball->dx = -ball->dx; // Bounce off right wall
    } else if (ball->x < 0) {
        ball->dx = -ball->dx; // Bounce off left wall
    }
    
    if (ball->y < 0) {
        ball->dy = -ball->dy; // Bounce off top wall
    } else if (ball->y >= HEIGHT) {
        ball->y = HEIGHT - 1; // Reset ball when it falls
    }
}

void update_bricks(Ball *ball) {
    if (ball->y < BRICK_ROWS && ball->x < BRICK_COLS * 5) {
        int row = ball->y;
        int col = ball->x / 5;
        if (bricks[row][col]) {
            bricks[row][col] = 0; // Remove brick
            ball->dy = -ball->dy; // Bounce ball
        }
    }
}

int main() {
    setup_terminal();
    srand(time(NULL));
    
    Ball ball = {WIDTH / 2, HEIGHT - 3, 1, -1};
    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    
    while (1) {
        draw_screen(ball, paddle);
        
        if (kbhit()) {
            char key = getchar();
            if (key == 'a' && paddle.x > 0) {
                paddle.x--;
            } else if (key == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) {
                paddle.x++;
            } else if (key == 'q') {
                break; // Quit the game
            }
        }
        
        update_ball(&ball);
        collision_detection(&ball, &paddle);
        update_bricks(&ball);
        usleep(100000); // Pause for a short amount of time
    }
    
    reset_terminal();
    return 0;
}