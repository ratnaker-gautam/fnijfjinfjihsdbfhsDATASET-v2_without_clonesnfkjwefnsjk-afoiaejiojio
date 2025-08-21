//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICKS 5
#define DELAY 30000

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

char field[HEIGHT][WIDTH];
int bricks[BRICKS][2];

void setup();
void draw();
void input();
void logic();
int kbhit();
char getch();
void place_bricks();
int check_collision(Ball *ball, Paddle *paddle);

int main() {
    setup();
    while (1) {
        draw();
        input();
        logic();
        usleep(DELAY);
    }
    return 0;
}

void setup() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                field[i][j] = '#'; // Border
            } else {
                field[i][j] = ' '; // Empty space
            }
        }
    }
    place_bricks();
}

void place_bricks() {
    srand(time(NULL));
    for (int i = 0; i < BRICKS; i++) {
        bricks[i][0] = rand() % (WIDTH - 2) + 1; // X position
        bricks[i][1] = rand() % (HEIGHT / 4) + 1; // Y position
        field[bricks[i][1]][bricks[i][0]] = '*'; // Brick
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(field[i][j]);
        }
        putchar('\n');
    }
}

void input() {
    if (kbhit()) {
        char c = getch();
        if (c == 27) {
            exit(0); // Exit on ESC key
        }
    }
}

void logic() {
    static Ball ball = {WIDTH / 2, HEIGHT - 2};
    static Paddle paddle = {WIDTH / 2 - 2, HEIGHT - 1};
    static int ball_dx = 1, ball_dy = -1;

    // Update ball position
    ball.x += ball_dx;
    ball.y += ball_dy;

    // Check for collisions
    if (ball.x <= 1 || ball.x >= WIDTH - 2) ball_dx *= -1;
    if (ball.y <= 1) ball_dy *= -1;
    if (ball.y >= HEIGHT - 1) {
        printf("Game Over!\n");
        exit(0);
    }

    // Check Paddle collision
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x <= paddle.x + 4) {
        ball_dy *= -1;
    }

    // Check Brick collision
    for (int i = 0; i < BRICKS; i++) {
        if (bricks[i][0] == ball.x && bricks[i][1] == ball.y) {
            ball_dy *= -1;
            field[bricks[i][1]][bricks[i][0]] = ' '; // Break the brick
            bricks[i][0] = 0; // Mark brick as broken
            bricks[i][1] = 0;
            break;
        }
    }

    // Draw paddle
    for (int i = 0; i <= 4; i++) {
        field[paddle.y][paddle.x + i] = '=';
    }

    // Clear old Paddle position
    for (int i = 0; i <= 4; i++) {
        field[paddle.y][paddle.x + i] = ' ';
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return 1;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

char getch() {
    char ch;
    system("stty raw");
    ch = getchar();
    system("stty cooked");
    return ch;
}