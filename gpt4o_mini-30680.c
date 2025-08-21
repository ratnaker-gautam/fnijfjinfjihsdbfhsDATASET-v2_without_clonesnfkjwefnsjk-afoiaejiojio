//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

char arena[HEIGHT][WIDTH];
int player_pos = HEIGHT / 2 - PADDLE_HEIGHT / 2;
int ai_pos = HEIGHT / 2 - PADDLE_HEIGHT / 2;
int ball_x, ball_y;
int ball_dir_x = 1, ball_dir_y = 1;

void setup() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0 || j == WIDTH - 1)
                putchar('|');
            else if (i == 0 || i == HEIGHT - 1)
                putchar('-');
            else if (j == 2 && i >= player_pos && i < player_pos + PADDLE_HEIGHT)
                putchar('#');
            else if (j == WIDTH - 3 && i >= ai_pos && i < ai_pos + PADDLE_HEIGHT)
                putchar('#');
            else if (i == ball_y && j == ball_x)
                putchar('o');
            else
                putchar(' ');
        }
        putchar('\n');
    }
    printf("Use 'w' and 's' to move the paddle, 'q' to quit.\n");
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_SETFL, fcntl(STDIN_FILENO, F_GETFL) | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_ai() {
    if (ball_y < ai_pos) {
        ai_pos = ai_pos > 0 ? ai_pos - BALL_SPEED : 0;
    } else if (ball_y > ai_pos + PADDLE_HEIGHT - 1) {
        ai_pos = ai_pos < HEIGHT - PADDLE_HEIGHT ? ai_pos + BALL_SPEED : HEIGHT - PADDLE_HEIGHT;
    }
}

void move_ball() {
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    if (ball_y <= 1 || ball_y >= HEIGHT - 2) {
        ball_dir_y = -ball_dir_y;
    }

    if (ball_x == 2 && ball_y >= player_pos && ball_y < player_pos + PADDLE_HEIGHT) {
        ball_dir_x = -ball_dir_x;
    } else if (ball_x == WIDTH - 3 && ball_y >= ai_pos && ball_y < ai_pos + PADDLE_HEIGHT) {
        ball_dir_x = -ball_dir_x;
    }

    if (ball_x <= 1 || ball_x >= WIDTH - 2) {
        setup();
    }
}

void process_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && player_pos > 0) {
            player_pos--;
        } else if (ch == 's' && player_pos < HEIGHT - PADDLE_HEIGHT) {
            player_pos++;
        } else if (ch == 'q') {
            exit(0);
        }
    }
}

int main() {
    setup();
    while (1) {
        draw();
        process_input();
        update_ai();
        move_ball();
        usleep(100000); // Sleep for 100 milliseconds
    }
    return 0;
}