//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void setup_terminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

void reset_terminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

int kbhit() {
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

void draw(Ball *ball, Paddle *player, Paddle *ai) {
    system("clear");
    char screen[HEIGHT][WIDTH + 1];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = EMPTY_CHAR;
        }
        screen[i][WIDTH] = '\0';
    }

    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (player->y + i < HEIGHT)
            screen[player->y + i][player->x] = PADDLE_CHAR;
        if (ai->y + i < HEIGHT)
            screen[ai->y + i][ai->x] = PADDLE_CHAR;
    }

    screen[ball->y][ball->x] = BALL_CHAR;

    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
    printf("Player controls: W (up), S (down)\n");
}

void ai_move(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y && ai->y > 0) {
        ai->y--;
    } else if (ball->y > ai->y + PADDLE_HEIGHT - 1 && ai->y + PADDLE_HEIGHT < HEIGHT) {
        ai->y++;
    }
}

int main() {
    setup_terminal();

    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {0, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    Paddle ai = {WIDTH - 1, HEIGHT / 2 - PADDLE_HEIGHT / 2};
    int ball_dir_x = 1, ball_dir_y = 1;

    while (1) {
        draw(&ball, &player, &ai);
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'w' && player.y > 0) player.y--;
            else if (ch == 's' && player.y + PADDLE_HEIGHT < HEIGHT) player.y++;
        }

        ai_move(&ball, &ai);

        ball.x += ball_dir_x;
        ball.y += ball_dir_y;

        if (ball.y <= 0 || ball.y >= HEIGHT - 1) ball_dir_y *= -1;
        
        if (ball.x <= 1) {
            if (ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
                ball_dir_x *= -1;
            } else {
                printf("AI wins! Game Over.\n");
                break;
            }
        } else if (ball.x >= WIDTH - 2) {
            if (ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
                ball_dir_x *= -1;
            } else {
                printf("Player wins! Game Over.\n");
                break;
            }
        }

        usleep(100000); // Control the game speed
    }

    reset_terminal();
    return 0;
}