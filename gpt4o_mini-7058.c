//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position ball;
    Position playerPaddle;
    Position aiPaddle;
    int ballDirX;
    int ballDirY;
} GameState;

void initializeGame(GameState *gs) {
    gs->ball.x = WIDTH / 2;
    gs->ball.y = HEIGHT / 2;
    gs->playerPaddle.x = 1;
    gs->playerPaddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    gs->aiPaddle.x = WIDTH - 2;
    gs->aiPaddle.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    gs->ballDirX = 1; // Move right initially
    gs->ballDirY = 1; // Move down initially
}

void drawGame(GameState *gs) {
    system("clear");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == gs->ball.x && y == gs->ball.y) {
                printf("%c", BALL_CHAR);
            } else if (x == gs->playerPaddle.x && y >= gs->playerPaddle.y && 
                       y < gs->playerPaddle.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else if (x == gs->aiPaddle.x && y >= gs->aiPaddle.y && 
                       y < gs->aiPaddle.y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR);
            } else {
                printf("%c", EMPTY_CHAR);
            }
        }
        printf("\n");
    }
    printf("Controls: Use 'w' to move up and 's' to move down. Press 'q' to quit.\n");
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

void updateAI(GameState *gs) {
    if (gs->ball.y < gs->aiPaddle.y) {
        gs->aiPaddle.y -= 1;
    } else if (gs->ball.y >= gs->aiPaddle.y + PADDLE_HEIGHT) {
        gs->aiPaddle.y += 1;
    }
}

void updateBall(GameState *gs) {
    gs->ball.x += gs->ballDirX;
    gs->ball.y += gs->ballDirY;

    if (gs->ball.y <= 0 || gs->ball.y >= HEIGHT - 1) {
        gs->ballDirY *= -1; // Bounce off top and bottom
    }

    if (gs->ball.x <= 0 || gs->ball.x >= WIDTH - 1) {
        gs->ballDirX *= -1; // Bounce off left and right
    }

    // Player paddle collision
    if (gs->ball.x == gs->playerPaddle.x) {
        if (gs->ball.y >= gs->playerPaddle.y && 
            gs->ball.y < gs->playerPaddle.y + PADDLE_HEIGHT) {
            gs->ballDirX = 1; // Bounce the ball back
        }
    }

    // AI paddle collision
    if (gs->ball.x == gs->aiPaddle.x) {
        if (gs->ball.y >= gs->aiPaddle.y && 
            gs->ball.y < gs->aiPaddle.y + PADDLE_HEIGHT) {
            gs->ballDirX = -1; // Bounce the ball back
        }
    }
}

void processInput(GameState *gs) {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && gs->playerPaddle.y > 0) {
            gs->playerPaddle.y -= 1; // Move up
        }
        if (ch == 's' && gs->playerPaddle.y < HEIGHT - PADDLE_HEIGHT) {
            gs->playerPaddle.y += 1; // Move down
        }
        if (ch == 'q') {
            exit(0); // Quit the game
        }
    }
}

int main() {
    GameState gameState;
    initializeGame(&gameState);

    while (1) {
        drawGame(&gameState);
        processInput(&gameState);
        updateAI(&gameState);
        updateBall(&gameState);
        usleep(100000); // Control the speed of the game
    }

    return 0;
}