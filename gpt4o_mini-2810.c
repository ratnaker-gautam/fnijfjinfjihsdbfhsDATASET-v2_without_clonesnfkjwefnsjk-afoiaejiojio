//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define H 20
#define W 40
#define PADDLE_W 6
#define BALL 'O'
#define PADDLE '|'
#define EMPTY ' '

char board[H][W];
int ball_x, ball_y, ball_dir_x, ball_dir_y;
int paddle_y, score;

void init();
void draw();
void input();
void logic();
void move_ai();
void handle_sigint(int sig) {
    printf("\nGame Over! Your score: %d\n", score);
    exit(0);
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

    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void init() {
    signal(SIGINT, handle_sigint);
    score = 0;
    ball_x = W / 2;
    ball_y = H / 2;
    ball_dir_x = 1;  // Direction of the ball movement
    ball_dir_y = 1;  // Direction of the ball movement
    paddle_y = H / 2 - PADDLE_W / 2;

    for(int i = 0; i < H; i++) {
        for(int j = 0; j < W; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void draw() {
    system("clear");
    for(int i = 0; i < W + 2; i++) printf("#");
    printf("\n");
    for(int i = 0; i < H; i++) {
        printf("#");
        for(int j = 0; j < W; j++) {
            printf("%c", board[i][j]);
        }
        printf("#\n");
    }
    for(int i = 0; i < W + 2; i++) printf("#");
    printf("\nScore: %d\n", score);
}

void input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'w' && paddle_y > 0) paddle_y--;
        else if (c == 's' && paddle_y < H - PADDLE_W) paddle_y++;
    }
}

void logic() {
    // Clear board
    for(int i = 0; i < H; i++) {
        for(int j = 0; j < W; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Ball movement
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Border collision
    if (ball_y <= 0 || ball_y >= H - 1) ball_dir_y *= -1;

    // Paddle collision
    if (ball_x == 1 && ball_y >= paddle_y && ball_y < paddle_y + PADDLE_W) {
        ball_dir_x *= -1;
        score++;
    }
    
    // AI logic
    move_ai();

    // AI paddle collision
    if (ball_x == W - 2 && ball_y >= paddle_y && ball_y < paddle_y + PADDLE_W) {
        ball_dir_x *= -1;
    }

    // Ball out of bounds
    if (ball_x <= 0 || ball_x >= W - 1) {
        ball_x = W / 2;
        ball_y = H / 2;
        ball_dir_x = -ball_dir_x;  // Reset ball direction
        score = score > 0 ? score - 1 : score;  // Decrease score if miss
    }

    // Update board
    board[ball_y][ball_x] = BALL;
    for (int i = 0; i < PADDLE_W; i++) {
        board[paddle_y + i][0] = PADDLE;          // Player paddle
        board[paddle_y + i][W - 1] = PADDLE;      // AI paddle
    }
}

void move_ai() {
    if (ball_y < paddle_y) paddle_y--;
    else if (ball_y > paddle_y + PADDLE_W - 1) paddle_y++;
    if (paddle_y < 0) paddle_y = 0;
    if (paddle_y + PADDLE_W > H) paddle_y = H - PADDLE_W;
}

int main() {
    init();
    while (1) {
        draw();
        input();
        logic();
        usleep(100000); // Sleep for 100 milliseconds
    }
    return 0;
}