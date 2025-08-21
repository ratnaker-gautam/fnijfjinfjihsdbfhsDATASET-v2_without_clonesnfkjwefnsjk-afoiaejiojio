//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 30
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define NUM_BLOCKS 5

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int isAlive;
} Block;

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

Paddle paddle;
Ball ball;
Block blocks[NUM_BLOCKS];

void init_game() {
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 1;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;

    for (int i = 0; i < NUM_BLOCKS; i++) {
        blocks[i].x = (i * (WIDTH / NUM_BLOCKS)) + 1;
        blocks[i].y = 1;
        blocks[i].isAlive = 1;
    }
}

void draw() {
    system("clear"); // Clear the screen for Linux
    
    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == paddle.y && j >= paddle.x && j < paddle.x + PADDLE_WIDTH)
                printf("=");
            else if (ball.y == i && ball.x == j)
                printf("O");
            else {
                int isBlock = 0;
                for (int k = 0; k < NUM_BLOCKS; k++) {
                    if (blocks[k].isAlive && blocks[k].x == j && blocks[k].y == i) {
                        printf("#");
                        isBlock = 1;
                        break;
                    }
                }
                if (!isBlock)
                    printf(" ");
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

void move_paddle(int direction) {
    paddle.x += direction;
    if (paddle.x < 0)
        paddle.x = 0;
    if (paddle.x > WIDTH - PADDLE_WIDTH)
        paddle.x = WIDTH - PADDLE_WIDTH;
}

void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dx *= -1;
    }
    
    if (ball.y <= 0) {
        ball.dy *= -1;
    }
    
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.dy *= -1;
    }
    
    if (ball.y >= HEIGHT) {
        printf("Game Over. Restarting...\n");
        init_game();
    }

    for (int i = 0; i < NUM_BLOCKS; i++) {
        if (blocks[i].isAlive && ball.x == blocks[i].x && ball.y == blocks[i].y) {
            blocks[i].isAlive = 0;
            ball.dy *= -1; 
        }
    }
}

void game_loop() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a') move_paddle(-1);
        else if (c == 'd') move_paddle(1);
    }
    
    update_ball();
    draw();
    usleep(100000); // Sleep for a bit to control the game speed

    game_loop(); // Recursive call for the game loop
}

int main() {
    srand(time(NULL));
    init_game();
    game_loop();

    return 0;
}