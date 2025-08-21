//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_HEIGHT 3
#define BALL_CHAR 'O'
#define PADDLE_CHAR '#'

struct Ball {
    int x, y;
    int dirX, dirY;
};

struct Paddle {
    int x, y;
};

struct Game {
    struct Ball ball;
    struct Paddle player;
    struct Paddle ai;
};

void initializeGame(struct Game *game) {
    game->ball.x = WIDTH / 2;
    game->ball.y = HEIGHT / 2;
    game->ball.dirX = 1;  // Ball goes right
    game->ball.dirY = 1;  // Ball goes down

    game->player.x = 2;        // Player paddle position
    game->player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;

    game->ai.x = WIDTH - 3;    // AI paddle position
    game->ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw(struct Game *game) {
    // Clear the screen
    printf("\033[H\033[J");

    // Draw the paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        if (game->player.y + i >= 0 && game->player.y + i < HEIGHT) {
            printf("\033[%d;%dH%c", game->player.y + i, game->player.x, PADDLE_CHAR);
        }
        if (game->ai.y + i >= 0 && game->ai.y + i < HEIGHT) {
            printf("\033[%d;%dH%c", game->ai.y + i, game->ai.x, PADDLE_CHAR);
        }
    }

    // Draw the ball
    printf("\033[%d;%dH%c", game->ball.y, game->ball.x, BALL_CHAR);
    fflush(stdout);
}

void updateBall(struct Game *game) {
    game->ball.x += game->ball.dirX;
    game->ball.y += game->ball.dirY;

    // Ball collision with top and bottom
    if (game->ball.y <= 0 || game->ball.y >= HEIGHT - 1) {
        game->ball.dirY *= -1;
    }

    // Ball collision with paddles
    if ((game->ball.x == game->player.x + 1 && game->ball.y >= game->player.y && game->ball.y < game->player.y + PADDLE_HEIGHT) ||
        (game->ball.x == game->ai.x - 1 && game->ball.y >= game->ai.y && game->ball.y < game->ai.y + PADDLE_HEIGHT)) {
        game->ball.dirX *= -1;
    }

    // Reset ball if it goes out of bounds
    if (game->ball.x <= 0 || game->ball.x >= WIDTH) {
        initializeGame(game);
    }
}

void updateAI(struct Game *game) {
    if (game->ball.y < game->ai.y) {
        game->ai.y--;
    } else if (game->ball.y > game->ai.y + PADDLE_HEIGHT - 1) {
        game->ai.y++;
    }

    // Keep AI paddle within bounds
    if (game->ai.y < 0) {
        game->ai.y = 0;
    } else if (game->ai.y > HEIGHT - PADDLE_HEIGHT) {
        game->ai.y = HEIGHT - PADDLE_HEIGHT;
    }
}

int kbhit(void) {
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

void movePlayer(struct Game *game) {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && game->player.y > 0) {
            game->player.y--;
        } else if (ch == 's' && game->player.y < HEIGHT - PADDLE_HEIGHT) {
            game->player.y++;
        }
    }
}

int main() {
    struct Game game;
    initializeGame(&game);

    while (1) {
        draw(&game);
        movePlayer(&game);
        updateAI(&game);
        updateBall(&game);
        usleep(100000);  // Control game speed
    }

    return 0;
}