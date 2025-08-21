//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '#'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Ball ball;
Paddle player, ai;
int ball_dir_x = 1, ball_dir_y = 1;
int player_score = 0, ai_score = 0;

void init_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    player.x = 2; // Player paddle on the left
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    ai.x = WIDTH - 3; // AI paddle on the right
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw() {
    system("clear"); // For Linux terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ball.x && y == ball.y)
                putchar(BALL_CHAR);
            else if (x == player.x && y >= player.y && y < player.y + PADDLE_HEIGHT)
                putchar(PADDLE_CHAR);
            else if (x == ai.x && y >= ai.y && y < ai.y + PADDLE_HEIGHT)
                putchar(PADDLE_CHAR);
            else
                putchar(EMPTY_CHAR);
        }
        putchar('\n');
    }
    printf("Player Score: %d | AI Score: %d\n", player_score, ai_score);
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
    if (ball.y < ai.y) {
        ai.y--;
    } else if (ball.y > ai.y + PADDLE_HEIGHT - 1) {
        ai.y++;
    }
}

void update_game() {
    ball.x += ball_dir_x;
    ball.y += ball_dir_y;

    // Ball collision with top and bottom
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball_dir_y *= -1;
    }

    // Ball collision with paddles
    if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
        ball_dir_x *= -1;
    }
    
    if (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT) {
        ball_dir_x *= -1;
    }

    // Scoring
    if (ball.x < 0) {
        ai_score++;
        init_game();
    } else if (ball.x >= WIDTH) {
        player_score++;
        init_game();
    }

    update_ai();
}

void control_player() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'w' && player.y > 0) {
            player.y--;
        } else if (c == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
            player.y++;
        }
    }
}

int main() {
    init_game();
    while (1) {
        draw();
        control_player();
        update_game();
        usleep(100000); // Control speed of the game
    }
    return 0;
}