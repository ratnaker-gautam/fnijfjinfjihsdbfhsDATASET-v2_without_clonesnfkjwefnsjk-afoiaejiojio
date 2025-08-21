//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_SIZE 3
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '='
#define AI_PADDLE_SYMBOL '|'
#define EMPTY_SPACE ' '

struct Ball {
    int x, y;
    int vel_x, vel_y;
};

struct Paddle {
    int y; // Paddle's vertical position
};

void clearScreen() {
    printf("\033[H\033[J");
}

void drawGame(struct Paddle *player, struct Paddle *ai, struct Ball *ball) {
    clearScreen();
    
    // Draw the borders
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (j == 0) {
                printf("%c", AI_PADDLE_SYMBOL);
                for (int k = 0; k < PADDLE_SIZE - 1; k++) {
                    if (i == ai->y + k) {
                        printf("%c", EMPTY_SPACE);
                    }
                    else {
                        printf(" ");
                    }
                }
            } 
            else if (j == WIDTH - 1) {
                if (i == player->y || i == player->y + 1 || i == player->y + 2) {
                    printf("%c", PADDLE_SYMBOL);
                } else {
                    printf(" ");
                }
            } 
            else if (i == ball->y && j == ball->x) {
                printf("%c", BALL_SYMBOL);
            } 
            else {
                printf(" ");
            }
        }
        printf("#\n");
    }
    
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (res >= 0) ? ch : 0;
}

void updateAI(struct Paddle *ai, struct Ball *ball) {
    if (ball->y < ai->y) {
        ai->y--;
    } else if (ball->y > ai->y + PADDLE_SIZE - 1) {
        ai->y++;
    }
}

int main() {
    struct Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
    struct Paddle player = {HEIGHT / 2 - 1};
    struct Paddle ai = {HEIGHT / 2 - 1};
    
    printf("Pong Game: Press 'q' to quit.\n");
    while (1) {
        drawGame(&player, &ai, &ball);
        updateAI(&ai, &ball);
        
        sleep(1); // Control the frame rate

        // Ball movement
        ball.x += ball.vel_x;
        ball.y += ball.vel_y;
        
        // Bounce off top and bottom
        if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
            ball.vel_y = -ball.vel_y;
        }

        // Check for paddle collision
        if (ball.x == WIDTH - 1) {
            if (ball.y >= player.y && ball.y < player.y + PADDLE_SIZE) {
                ball.vel_x = -ball.vel_x;
            } else {
                printf("AI Wins!\n");
                break;
            }
        }

        if (ball.x == 0) {
            if (ball.y >= ai.y && ball.y < ai.y + PADDLE_SIZE) {
                ball.vel_x = -ball.vel_x;
            } else {
                printf("Player Wins!\n");
                break;
            }
        }

        // Handle user input
        if (kbhit()) {
            char ch = kbhit();
            if (ch == 'q') {
                break;
            } else if (ch == 'w' && player.y > 0) {
                player.y--;
            } else if (ch == 's' && player.y < HEIGHT - PADDLE_SIZE) {
                player.y++;
            }
        }
    }

    return 0;
}