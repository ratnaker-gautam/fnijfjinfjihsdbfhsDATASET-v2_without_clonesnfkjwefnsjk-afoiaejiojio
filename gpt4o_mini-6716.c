//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PLAYER_HEIGHT 4
#define AI_HEIGHT 4
#define BALL 'O'
#define PLAYER '|'
#define AI '|'
#define EMPTY ' '

int ball_x, ball_y, ball_dir_x, ball_dir_y;
int player_y, ai_y;
int running = 1;

void initialize_game() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dir_x = 1;
    ball_dir_y = 1;
    player_y = HEIGHT / 2 - PLAYER_HEIGHT / 2;
    ai_y = HEIGHT / 2 - AI_HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ball_x && y == ball_y) {
                putchar(BALL);
            } else if (x == 1 && y >= player_y && y < player_y + PLAYER_HEIGHT) {
                putchar(PLAYER);
            } else if (x == WIDTH - 2 && y >= ai_y && y < ai_y + AI_HEIGHT) {
                putchar(AI);
            } else {
                putchar(EMPTY);
            }
        }
        putchar('\n');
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

void *input_thread(void *arg) {
    while (running) {
        if (kbhit()) {
            char c = getchar();
            if (c == 'q') {
                running = 0;
            }
            if (c == 'w' && player_y > 0) {
                player_y--;
            }
            if (c == 's' && player_y < HEIGHT - PLAYER_HEIGHT) {
                player_y++;
            }
        }
        usleep(10000);
    }
    return NULL;
}

void update() {
    // Update ball position
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Ball collision with walls
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dir_y = -ball_dir_y;
    }

    // Ball collision with player paddle
    if (ball_x == 1 && ball_y >= player_y && ball_y < player_y + PLAYER_HEIGHT) {
        ball_dir_x = -ball_dir_x;
    }

    // Ball collision with AI paddle
    if (ball_x == WIDTH - 2 && ball_y >= ai_y && ball_y < ai_y + AI_HEIGHT) {
        ball_dir_x = -ball_dir_x;
    }

    // AI movement
    if (ball_x < WIDTH / 2) {
        if (ball_y < ai_y) {
            ai_y = (ai_y > 0) ? ai_y - 1 : 0;
        } else if (ball_y >= ai_y + AI_HEIGHT) {
            ai_y = (ai_y < HEIGHT - AI_HEIGHT) ? ai_y + 1 : HEIGHT - AI_HEIGHT;
        }
    }
}

int main() {
    pthread_t input_tid;

    initialize_game();
    pthread_create(&input_tid, NULL, input_thread, NULL);

    while (running) {
        draw();
        update();
        usleep(100000);
    }

    pthread_join(input_tid, NULL);
    return 0;
}