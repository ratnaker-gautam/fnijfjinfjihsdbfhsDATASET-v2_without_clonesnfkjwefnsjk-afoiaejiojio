//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <sys/ioctl.h>
#include <signal.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, dx, dy;
} Ball;

Paddle player;
Paddle ai;
Ball ball;
int running = 1;

void setup() {
    player.x = 1; 
    player.y = HEIGHT / 2;
    ai.x = WIDTH - 2; 
    ai.y = HEIGHT / 2;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1; 
    ball.dy = 1;
}

void draw() {
    system("clear");
    for (int i = 0; i <= WIDTH; i++) printf("-");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j <= WIDTH; j++) {
            if (j == 0) {
                if (i == player.y) printf("P");
                else if (i == ai.y) printf("A");
                else printf(" ");
            } else if (j == WIDTH) {
                printf(" ");
            } else if (j == ball.x && i == ball.y) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    for (int i = 0; i <= WIDTH; i++) printf("-");
    printf("\n");
}

void update_ai() {
    if (ball.y < ai.y) {
        ai.y--;
    } else if (ball.y > ai.y) {
        ai.y++;
    }
}

void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Bounce off top and bottom walls
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.dy *= -1;
    }

    // Bounce off paddles
    if (ball.x == player.x && ball.y == player.y) {
        ball.dx *= -1;
    }
    if (ball.x == ai.x && ball.y == ai.y) {
        ball.dx *= -1;
    }

    // Reset ball if it goes out of bounds
    if (ball.x < 0 || ball.x > WIDTH) {
        setup();
    }
}

void int_handler(int sig) {
    running = 0;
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

void move_player(int dir) {
    if (dir == 1 && player.y > 0) player.y--;
    if (dir == -1 && player.y < HEIGHT - 1) player.y++;
}

int main() {
    setup();
    signal(SIGINT, int_handler);

    while (running) {
        draw();
        update_ai();
        update_ball();

        int input = kbhit();
        if (input == 'w') move_player(1);
        if (input == 's') move_player(-1);

        usleep(100000);  // sleep for 100 milliseconds
    }

    return 0;
}