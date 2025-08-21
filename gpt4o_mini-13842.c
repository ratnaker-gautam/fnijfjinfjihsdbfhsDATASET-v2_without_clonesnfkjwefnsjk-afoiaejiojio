//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Ball ball;
Paddle player, ai;

void initialize() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.x = 1; // Start moving right
    ball.y = 1; // Start moving down
    player.x = 1;
    player.y = HEIGHT / 2;
    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2;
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

void render() {
    system("clear"); // Clear the console

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1) {
                printf("#"); // Walls
            } else if (x == ball.x && y == ball.y) {
                printf("O"); // Ball
            } else if (x == player.x && y >= player.y - 1 && y <= player.y + 1) {
                printf("|"); // Player Paddle
            } else if (x == ai.x && y >= ai.y - 1 && y <= ai.y + 1) {
                printf("|"); // AI Paddle
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
}

void update() {
    // Move the ball
    ball.x += 1; // Move right
    ball.y += 1; // Move down

    // Bounce off walls
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball.y = (ball.y <= 0) ? 1 : HEIGHT - 2;
    }

    // Bounce off paddles
    if (ball.x == player.x + 1 && ball.y >= player.y - 1 && ball.y <= player.y + 1) {
        ball.x = player.x + 1;
    } else if (ball.x == ai.x - 1 && ball.y >= ai.y - 1 && ball.y <= ai.y + 1) {
        ball.x = ai.x - 1;
    }

    // Reset ball if it goes out of bounds
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        initialize(); // Reinitialize game on goal
    }

    // Simple AI movement
    if (ball.y < ai.y) {
        ai.y--;
    } else if (ball.y > ai.y) {
        ai.y++;
    }

    // Keep AI paddle within bounds
    if (ai.y < 1) {
        ai.y = 1;
    } else if (ai.y > HEIGHT - 2) {
        ai.y = HEIGHT - 2;
    }
}

void handle_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'w' && player.y > 1) {
            player.y--;
        } else if (c == 's' && player.y < HEIGHT - 2) {
            player.y++;
        }
    }
}

int main() {
    initialize();

    while (1) {
        render();
        handle_input();
        update();
        usleep(100000); // Control the game speed
    }

    return 0;
}