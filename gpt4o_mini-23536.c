//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL_SPEED 1

char screen[HEIGHT][WIDTH + 1];
int ball_x, ball_y;
int ball_dx, ball_dy;
int player1_y, player2_y;
int player1_score, player2_score;

void clear_screen() {
    printf("\033[H\033[J");
}

void draw() {
    clear_screen();
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (y == 0 || y == HEIGHT - 1) {
                screen[y][x] = '-';
            } else if (x == 0 || x == WIDTH - 1) {
                screen[y][x] = '|';
            } else {
                screen[y][x] = ' ';
            }
        }
        strcpy(screen[y] + WIDTH, "\0");
    }

    for (int i = 0; i < PADDLE_HEIGHT; ++i) {
        if (player1_y + i < HEIGHT - 1) {
            screen[player1_y + i][1] = '#';
        }
        if (player2_y + i < HEIGHT - 1) {
            screen[player2_y + i][WIDTH - 2] = '#';
        }
    }
    
    screen[ball_y][ball_x] = 'O';
    
    printf("\nPlayer 1: %d | Player 2: %d\n", player1_score, player2_score);
    for (int y = 0; y < HEIGHT; ++y) {
        printf("%s\n", screen[y]);
    }
    fflush(stdout);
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
        return 1;
    }
    return 0;
}

void update_ai() {
    if (ball_y < player2_y) {
        player2_y--;
    } else if (ball_y > player2_y + PADDLE_HEIGHT - 1) {
        player2_y++;
    }
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dy = -ball_dy;
    }

    if (ball_x <= 1) {
        if (ball_y >= player1_y && ball_y < player1_y + PADDLE_HEIGHT) {
            ball_dx = -ball_dx;
        } else {
            player2_score++;
            ball_x = WIDTH / 2;
            ball_y = HEIGHT / 2;
        }
    } else if (ball_x >= WIDTH - 2) {
        if (ball_y >= player2_y && ball_y < player2_y + PADDLE_HEIGHT) {
            ball_dx = -ball_dx;
        } else {
            player1_score++;
            ball_x = WIDTH / 2;
            ball_y = HEIGHT / 2;
        }
    }
}

void process_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && player1_y > 0) {
            player1_y--;
        } else if (ch == 's' && player1_y + PADDLE_HEIGHT < HEIGHT - 1) {
            player1_y++;
        } else if (ch == 'q') {
            exit(0); // Exit the game
        }
    }
}

int main() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = BALL_SPEED;
    ball_dy = BALL_SPEED;
    player1_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    player2_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    player1_score = 0;
    player2_score = 0;

    while (1) {
        process_input();
        update_ai();
        update_ball();
        draw();
        usleep(100000); // Control frame rate
    }

    return 0;
}