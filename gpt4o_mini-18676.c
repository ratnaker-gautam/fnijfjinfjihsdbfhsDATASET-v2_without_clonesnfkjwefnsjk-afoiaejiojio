//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/select.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_CHAR 'O'
#define PADDLE_CHAR '='
#define BRICK_CHAR '#'

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int x;
    int y;
    int destroyed;
} Brick;

Ball ball;
Paddle paddles[2];
Brick bricks[60];
int brick_count = 0;
int game_over = 0;
int player_count = 2;

void setup_bricks() {
    for (int i = 0; i < 60; i++) {
        bricks[i].x = (i % 10) * 4 + 2;
        bricks[i].y = (i / 10) * 2 + 1;
        bricks[i].destroyed = 0;
    }
    brick_count = 60;
}

void initialize_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    paddles[0].x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddles[0].y = HEIGHT - 1;
    paddles[1].x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddles[1].y = 0;
    setup_bricks();
}

void draw_board() {
    system("clear");
    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball.y && j == ball.x)
                putchar(BALL_CHAR);
            else if (i == paddles[0].y && j >= paddles[0].x && j < paddles[0].x + PADDLE_WIDTH)
                putchar(PADDLE_CHAR);
            else if (i == paddles[1].y && j >= paddles[1].x && j < paddles[1].x + PADDLE_WIDTH)
                putchar(PADDLE_CHAR);
            else {
                int found_brick = 0;
                for (int k = 0; k < 60; k++) {
                    if (!bricks[k].destroyed && bricks[k].x == j && bricks[k].y == i) {
                        putchar(BRICK_CHAR);
                        found_brick = 1;
                        break;
                    }
                }
                if (!found_brick) putchar(' ');
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void move_ball() {
    ball.y++;
    if (ball.y >= HEIGHT) {
        game_over = 1;
    }
    for (int k = 0; k < 60; k++) {
        if (!bricks[k].destroyed && ball.x == bricks[k].x && ball.y == bricks[k].y) {
            bricks[k].destroyed = 1;
            ball.y--;
            break;
        }
    }
}

void move_paddle(int player, int direction) {
    paddles[player].x += direction;
    if (paddles[player].x < 0) paddles[player].x = 0;
    if (paddles[player].x > WIDTH - PADDLE_WIDTH) paddles[player].x = WIDTH - PADDLE_WIDTH;
}

int main() {
    initialize_game();
    int player_input;

    while (!game_over) {
        draw_board();
        player_input = kbhit();

        if (player_input == 'a') move_paddle(0, -1);
        if (player_input == 'd') move_paddle(0, 1);
        if (player_input == 'j') move_paddle(1, -1);
        if (player_input == 'l') move_paddle(1, 1);

        move_ball();
        usleep(200000);
    }

    printf("Game Over!\n");
    return 0;
}