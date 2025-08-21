//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define WIDTH 40
#define HEIGHT 20

char ball_char = 'O';
char paddle_char = '|';
char opponent_char = '|';

int ball_x, ball_y, ball_dx, ball_dy;
int player_paddle_y, opponent_paddle_y;

void initialize_game() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = 1; // Ball direction
    ball_dy = 1;
    player_paddle_y = HEIGHT / 2;
    opponent_paddle_y = HEIGHT / 2;
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void draw_game() {
    system("clear");
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            if (x == ball_x && y == ball_y) {
                putchar(ball_char);
            } else if (x == 0 && y >= player_paddle_y - 1 && y <= player_paddle_y + 1) {
                putchar(paddle_char);
            } else if (x == WIDTH - 1 && y >= opponent_paddle_y - 1 && y <= opponent_paddle_y + 1) {
                putchar(opponent_char);
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
    }
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if(ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dy = -ball_dy;
    }

    if (ball_x <= 1) {
        if (ball_y >= player_paddle_y - 1 && ball_y <= player_paddle_y + 1) {
            ball_dx = -ball_dx;
        } else {
            printf("You lose!\n");
            exit(0);
        }
    }

    if (ball_x >= WIDTH - 2) {
        if (ball_y >= opponent_paddle_y - 1 && ball_y <= opponent_paddle_y + 1) {
            ball_dx = -ball_dx;
        } else {
            printf("Opponent wins!\n");
            exit(0);
        }
    }
}

void update_opponent() {
    if (ball_y < opponent_paddle_y - 1) {
        opponent_paddle_y--;
    } else if (ball_y > opponent_paddle_y + 1) {
        opponent_paddle_y++;
    }
}

void handle_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && player_paddle_y > 1) {
            player_paddle_y--;
        } else if (ch == 's' && player_paddle_y < HEIGHT - 2) {
            player_paddle_y++;
        }
    }
}

int main() {
    initialize_game();

    while (1) {
        draw_game();
        update_ball();
        update_opponent();
        handle_input();
        usleep(100000); // Control the game speed
    }

    return 0;
}