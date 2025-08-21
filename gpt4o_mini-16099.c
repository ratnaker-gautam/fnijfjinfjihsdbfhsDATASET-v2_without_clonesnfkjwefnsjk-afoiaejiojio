//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define BRICKS 7

enum { EMPTY, BRICK, PADDLE, BALL };

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

typedef struct {
    int bricks[BRICKS][3]; // brick position and type
    int score;
    int lives;
    int paddleX;
    Ball ball;
} GameState;

void initGame(GameState *game) {
    game->lives = 3;
    game->score = 0;
    game->paddleX = WIDTH / 2 - 1;
    game->ball.x = WIDTH / 2;
    game->ball.y = HEIGHT - 3;
    game->ball.dirX = 1;
    game->ball.dirY = -1;

    // Initialize bricks
    int brickCount = 0;
    for (int i = 0; i < BRICKS; i++) {
        if (brickCount < 7) {
            game->bricks[brickCount][0] = (i % 7) * 4 + 2; // x position
            game->bricks[brickCount][1] = 1; // y position
            game->bricks[brickCount][2] = 1; // type
            brickCount++;
        }
    }
}

void drawGame(GameState *game) {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char ch = ' ';
            for (int b = 0; b < BRICKS; b++) {
                if (game->bricks[b][1] == y && game->bricks[b][0] == x) {
                    ch = '#'; // Draw brick
                }
            }
            if (game->paddleX == x && y == HEIGHT - 1) {
                ch = '-'; // Draw paddle
            }
            if (game->ball.x == x && game->ball.y == y) {
                ch = 'O'; // Draw ball
            }
            printf("%c", ch);
        }
        printf("\n");
    }
    printf("Score: %d  Lives: %d\n", game->score, game->lives);
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable buffering and echo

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

void updateBall(GameState *game) {
    game->ball.x += game->ball.dirX;
    game->ball.y += game->ball.dirY;

    // Ball collision with walls
    if (game->ball.x >= WIDTH || game->ball.x < 0) {
        game->ball.dirX *= -1;
    }
    if (game->ball.y < 0) {
        game->ball.dirY *= -1;
    }
    if (game->ball.y >= HEIGHT) {
        game->lives--;
        game->ball.x = WIDTH / 2;
        game->ball.y = HEIGHT - 3;
        game->ball.dirX = 1;
        game->ball.dirY = -1;
    }

    // Ball collision with paddle
    if (game->ball.y == HEIGHT - 1 && (game->ball.x >= game->paddleX && game->ball.x < game->paddleX + 2)) {
        game->ball.dirY *= -1;
        game->score++;
    }

    // Ball collision with bricks
    for (int b = 0; b < BRICKS; b++) {
        if (game->bricks[b][2] == 1 && game->ball.x == game->bricks[b][0] && game->ball.y == game->bricks[b][1]) {
            game->bricks[b][2] = 0; // Remove the brick
            game->ball.dirY *= -1;
            game->score += 5;
        }
    }
}

void movePaddle(GameState *game, int direction) {
    if (direction == 1) {
        if (game->paddleX < WIDTH - 2) game->paddleX++;
    }
    else if (direction == -1) {
        if (game->paddleX > 0) game->paddleX--;
    }
}

int main(void) {
    GameState game;
    initGame(&game);

    while (game.lives > 0) {
        drawGame(&game);
        updateBall(&game);

        if (kbhit()) {
            char c = getchar();
            if (c == 'a') movePaddle(&game, -1);
            else if (c == 'd') movePaddle(&game, 1);
        }

        usleep(100000); // Slow down the game
    }

    printf("Game Over! Final Score: %d\n", game.score);
    return 0;
}