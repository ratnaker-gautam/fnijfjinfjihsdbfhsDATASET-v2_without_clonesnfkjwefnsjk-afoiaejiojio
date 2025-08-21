//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
    int score;
} Paddle;

struct termios original_tio;

void initTermios() {
    tcgetattr(STDIN_FILENO, &original_tio);
    struct termios new_tio = original_tio;
    new_tio.c_lflag &= ~ICANON & ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio);
}

void resetTermios() {
    tcsetattr(STDIN_FILENO, TCSANOW, &original_tio);
}

bool kbhit() {
    struct termios oldtio;
    tcgetattr(STDIN_FILENO, &oldtio);
    struct termios newtio = oldtio;
    newtio.c_lflag &= ~ICANON & ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newtio);
    
    int oldf = fcntl(STDIN_FILENO, F_GETFL);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    char ch;
    bool hit = read(STDIN_FILENO, &ch, 1) > 0;
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldtio);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return hit;
}

void draw(Ball ball, Paddle player, Paddle ai) {
    system("clear"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT-1) {
                printf("-");
            } else if (j == ball.x && i == ball.y) {
                printf("O");
            } else if (j == player.x && (i >= player.y && i < player.y + 4)) {
                printf("|");
            } else if (j == ai.x && (i >= ai.y && i < ai.y + 4)) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("Player Score: %d | AI Score: %d\n", player.score, ai.score);
}

void updateBallPosition(Ball *ball, Paddle *player, Paddle *ai) {
    // Simple physics to move the ball
    ball->x += (ball->x < WIDTH / 2 ? 1 : -1);
    ball->y += (ball->y < HEIGHT / 2 ? 1 : -1);

    // Ball collision with top and bottom
    if (ball->y <= 1 || ball->y >= HEIGHT - 2) {
        ball->y = (ball->y <= 1) ? 2 : HEIGHT - 3;
    }

    // Ball collision with paddles
    if (ball->x == player->x + 1 && ball->y >= player->y && ball->y < player->y + 4) {
        ball->x += 1;
    } else if (ball->x == ai->x - 1 && ball->y >= ai->y && ball->y < ai->y + 4) {
        ball->x -= 1;
    }

    // Check for scoring
    if (ball->x < 1) {
        ai->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    } else if (ball->x > WIDTH - 2) {
        player->score++;
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

void updateAI(Paddle *ai, Ball *ball) {
    // Simple AI: Moves up or down based on ball position
    if (ball->y < ai->y) {
        ai->y = (ai->y > 1) ? ai->y - 1 : 1;
    } else if (ball->y >= ai->y + 4) {
        ai->y = (ai->y < HEIGHT - 5) ? ai->y + 1 : HEIGHT - 5;
    }
}

int main() {
    initTermios();
    
    Ball ball = {WIDTH / 2, HEIGHT / 2};
    Paddle player = {1, HEIGHT / 2 - 2, 0};
    Paddle ai = {WIDTH - 2, HEIGHT / 2 - 2, 0};

    while (true) {
        draw(ball, player, ai);
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'q') break; // Quit the game
            if (ch == 'w') {
                player.y = (player.y > 1) ? player.y - 1 : 1;
            }
            if (ch == 's') {
                player.y = (player.y < HEIGHT - 5) ? player.y + 1 : HEIGHT - 5;
            }
        }

        updateBallPosition(&ball, &player, &ai);
        updateAI(&ai, &ball);
        
        usleep(100000); // Sleep for 100 milliseconds
    }

    resetTermios();
    return 0;
}