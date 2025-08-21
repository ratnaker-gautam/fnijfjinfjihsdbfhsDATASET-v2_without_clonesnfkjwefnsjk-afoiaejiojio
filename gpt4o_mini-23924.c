//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point paddle;
    int score;
} Player;

void setup(Player *p1, Player *p2, Point *ball);
void draw(Player *p1, Player *p2, Point *ball);
void input(Player *p1);
void logic(Player *p1, Player *p2, Point *ball);
void ai(Player *p2, Point *ball);
int kbhit(void);
void clear_screen(void);
void delay(int milliseconds);

int main() {
    Player p1, p2;
    Point ball;
    setup(&p1, &p2, &ball);

    while (true) {
        clear_screen();
        draw(&p1, &p2, &ball);
        logic(&p1, &p2, &ball);
        input(&p1);
        ai(&p2, &ball);
        delay(100);
    }
    return 0;
}

void setup(Player *p1, Player *p2, Point *ball) {
    p1->paddle.x = 1;
    p1->paddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    p1->score = 0;

    p2->paddle.x = WIDTH - 2;
    p2->paddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    p2->score = 0;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
}

void draw(Player *p1, Player *p2, Point *ball) {
    for (int y = 0; y < HEIGHT + 1; y++) {
        for (int x = 0; x < WIDTH + 2; x++) {
            if (x == 0 || x == WIDTH + 1) {
                printf("#");
            } else if (y == 0 || y == HEIGHT) {
                printf("#");
            } else if (x == p1->paddle.x && y >= p1->paddle.y && y < p1->paddle.y + PADDLE_HEIGHT) {
                printf("|");
            } else if (x == p2->paddle.x && y >= p2->paddle.y && y < p2->paddle.y + PADDLE_HEIGHT) {
                printf("|");
            } else if (x == ball->x && y == ball->y) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Player 1 Score: %d\tPlayer 2 Score: %d\n", p1->score, p2->score);
}

void input(Player *p1) {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && p1->paddle.y > 0) {
            p1->paddle.y--;
        } else if (ch == 's' && p1->paddle.y < HEIGHT - PADDLE_HEIGHT) {
            p1->paddle.y++;
        }
    }
}

void logic(Player *p1, Player *p2, Point *ball) {
    static int ball_dx = BALL_SPEED, ball_dy = BALL_SPEED;

    ball->x += ball_dx;
    ball->y += ball_dy;

    if (ball->y <= 0 || ball->y >= HEIGHT - 1)
        ball_dy *= -1;

    if (ball->x == p1->paddle.x + 1 && ball->y >= p1->paddle.y && ball->y < p1->paddle.y + PADDLE_HEIGHT) {
        ball_dx *= -1;
    } else if (ball->x == p2->paddle.x - 1 && ball->y >= p2->paddle.y && ball->y < p2->paddle.y + PADDLE_HEIGHT) {
        ball_dx *= -1;
    }

    if (ball->x < 0) {
        p2->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    } else if (ball->x > WIDTH) {
        p1->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void ai(Player *p2, Point *ball) {
    if (ball->y < p2->paddle.y) {
        if (p2->paddle.y > 0)
            p2->paddle.y--;
    } else if (ball->y > p2->paddle.y + PADDLE_HEIGHT - 1) {
        if (p2->paddle.y < HEIGHT - PADDLE_HEIGHT)
            p2->paddle.y++;
    }
}

int kbhit(void) {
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

void clear_screen() {
    printf("\033[H\033[J");
}

void delay(int milliseconds) {
    usleep(milliseconds * 1000);
}