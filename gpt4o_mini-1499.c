//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SPEED 1

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void initializeGame(Ball *ball, Paddle *player, Paddle *opponent) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    player->x = 1;
    player->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    opponent->x = WIDTH - 2;
    opponent->y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw(Ball *ball, Paddle *player, Paddle *opponent) {
    system("clear"); // Clear the screen
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (x == ball->x && y == ball->y) {
                printf("O"); // Draw the ball
            } else if (x == player->x && y >= player->y && y < player->y + PADDLE_HEIGHT) {
                printf("|"); // Draw player's paddle
            } else if (x == opponent->x && y >= opponent->y && y < opponent->y + PADDLE_HEIGHT) {
                printf("|"); // Draw opponent's paddle
            } else {
                printf(" "); // Draw empty space
            }
        }
        printf("\n");
    }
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

void updateAI(Paddle *opponent, Ball *ball) {
    if (ball->y < opponent->y) {
        opponent->y--; // Move up
    } else if (ball->y > opponent->y + PADDLE_HEIGHT - 1) {
        opponent->y++; // Move down
    }
}

int main() {
    Ball ball;
    Paddle player, opponent;
    int dx = BALL_SPEED, dy = BALL_SPEED;

    initializeGame(&ball, &player, &opponent);

    while (1) {
        draw(&ball, &player, &opponent);
        
        int key = kbhit();
        if (key == 'w' && player.y > 0) {
            player.y--; // Move player's paddle up
        } else if (key == 's' && player.y + PADDLE_HEIGHT < HEIGHT) {
            player.y++; // Move player's paddle down
        } else if (key == 'q') {
            break; // Quit the game
        }

        // Update AI opponent
        updateAI(&opponent, &ball);
        
        // Update ball position
        ball.x += dx;
        ball.y += dy;

        if (ball.y >= HEIGHT || ball.y < 0) {
            dy = -dy; // Bounce off the top and bottom
        }
        if (ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) {
            dx = -dx; // Bounce off player's paddle
        }
        if (ball.x == opponent.x - 1 && ball.y >= opponent.y && ball.y < opponent.y + PADDLE_HEIGHT) {
            dx = -dx; // Bounce off opponent's paddle
        }

        usleep(100000); // Control the speed of the game
    }

    printf("Thanks for playing! Goodbye!\n");
    return 0;
}