//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <signal.h>
#include <time.h>
#include <sys/ioctl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define EMPTY_SPACE ' '

int ball_x, ball_y, ball_direction_x, ball_direction_y;
int player_paddle_pos, ai_paddle_pos;
int player_score = 0, ai_score = 0;

void initialize() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_direction_x = 1;
    ball_direction_y = 1;
    player_paddle_pos = HEIGHT / 2 - PADDLE_SIZE / 2;
    ai_paddle_pos = HEIGHT / 2 - PADDLE_SIZE / 2;
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0) {
                printf("%c", PADDLE_SYMBOL); // left paddle
            } else if (x == WIDTH - 1) {
                printf("%c", PADDLE_SYMBOL); // right paddle
            } else if (x == ball_x && y == ball_y) {
                printf("%c", BALL_SYMBOL);
            } else if (x == 1 && y >= player_paddle_pos && y < player_paddle_pos + PADDLE_SIZE) {
                printf("%c", PADDLE_SYMBOL); // draw player paddle
            } else if (x == WIDTH - 2 && y >= ai_paddle_pos && y < ai_paddle_pos + PADDLE_SIZE) {
                printf("%c", PADDLE_SYMBOL); // draw AI paddle
            } else {
                printf("%c", EMPTY_SPACE);
            }
        }
        printf("\n");
    }
    printf("Player Score: %d || AI Score: %d\n", player_score, ai_score);
}

void update_ai() {
    if (ball_y < ai_paddle_pos) {
        ai_paddle_pos--;
    }
    if (ball_y > ai_paddle_pos + PADDLE_SIZE - 1) {
        ai_paddle_pos++;
    }
    // Prevent AI paddle from moving out of bounds
    if (ai_paddle_pos < 0) ai_paddle_pos = 0;
    if (ai_paddle_pos > HEIGHT - PADDLE_SIZE) ai_paddle_pos = HEIGHT - PADDLE_SIZE;
}

void update_ball() {
    ball_x += ball_direction_x;
    ball_y += ball_direction_y;

    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_direction_y = -ball_direction_y;
    }

    if (ball_x <= 1 && ball_y >= player_paddle_pos && ball_y < player_paddle_pos + PADDLE_SIZE) {
        ball_direction_x = -ball_direction_x;
    }
    
    if (ball_x >= WIDTH - 2 && ball_y >= ai_paddle_pos && ball_y < ai_paddle_pos + PADDLE_SIZE) {
        ball_direction_x = -ball_direction_x;
    }

    if (ball_x < 1) {
        ai_score++;
        initialize();
    }
    
    if (ball_x > WIDTH - 2) {
        player_score++;
        initialize();
    }
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); 
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void handle_input() {
    if (getch() == 'w' && player_paddle_pos > 0) {
        player_paddle_pos--;
    }
    if (getch() == 's' && player_paddle_pos < HEIGHT - PADDLE_SIZE) {
        player_paddle_pos++;
    }
}

void setup_signal_handler() {
    struct sigaction sa;
    sa.sa_handler = SIG_IGN;
    sigaction(SIGINT, &sa, NULL);
}

int main() {
    initialize();
    setup_signal_handler();

    while (1) {
        draw();
        handle_input();
        update_ai();
        update_ball();
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}