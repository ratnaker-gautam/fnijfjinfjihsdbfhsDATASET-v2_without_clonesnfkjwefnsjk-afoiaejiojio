//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 1
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int y; // Paddle position
} Paddle;

Ball ball;
Paddle player, ai;
int player_score = 0, ai_score = 0;
int ball_dir_x = 1, ball_dir_y = 1;
int game_running = 1;

void init_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) printf("#");
            if (j == ball.x && i == ball.y) {
                printf("%c", BALL_CHAR);
            } else if (j == 1 && (i >= player.y && i < player.y + PADDLE_HEIGHT)) {
                printf("%c", PADDLE_CHAR);
            } else if (j == WIDTH - 1 && (i >= ai.y && i < ai.y + PADDLE_HEIGHT)) {
                printf("%c", PADDLE_CHAR);
            } else {
                printf(" ");
            }
            if (j == WIDTH - 1) printf("#");
        }
        printf("\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\nScore: Player %d - AI %d\n", player_score, ai_score);
}

void update_ai() {
    if (ai.y + PADDLE_HEIGHT / 2 < ball.y) {
        ai.y++;
    } else if (ai.y + PADDLE_HEIGHT / 2 > ball.y) {
        ai.y--;
    }
}

int kbhit() {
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

void update_ball() {
    ball.x += ball_dir_x;
    ball.y += ball_dir_y;

    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball_dir_y *= -1; // Bounce off top and bottom
    }
    
    if (ball.x == 1 && (ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT)) {
        ball_dir_x *= -1; // Bounce off player's paddle
    } else if (ball.x == WIDTH - 1 && (ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT)) {
        ball_dir_x *= -1; // Bounce off AI's paddle
    }

    if (ball.x < 0) {
        ai_score++;
        init_game();
    } else if (ball.x > WIDTH) {
        player_score++;
        init_game();
    }
}

void process_input() {
    int ch = kbhit();
    if (ch == 'w' && player.y > 0) {
        player.y--;
    } else if (ch == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
        player.y++;
    } else if (ch == 'q') {
        game_running = 0;
    }
}

void game_loop() {
    while (game_running) {
        process_input();
        update_ai();
        update_ball();
        draw();
        usleep(100000); // Sleep for a short duration
    }
}

int main() {
    signal(SIGINT, SIG_IGN); // Ignore Ctrl+C interrupt
    init_game();
    game_loop();

    printf("Game Over! Final Score: Player %d - AI %d\n", player_score, ai_score);
    return 0;
}