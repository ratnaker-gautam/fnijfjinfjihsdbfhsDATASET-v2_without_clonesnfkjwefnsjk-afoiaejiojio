//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define AI_SPEED 2

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Ball ball;
Paddle player, ai;
int ball_direction_x = 1, ball_direction_y = 1;

// Function to configure terminal for non-blocking input
void configure_terminal() {
    struct termios newt;
    tcgetattr(0, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
}

// Function to reset terminal settings
void reset_terminal() {
    struct termios newt;
    tcgetattr(0, &newt);
    newt.c_lflag |= (ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
}

// Function to check for keyboard input
int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    return (c != EOF) ? c : -1;
}

// Function to initialize game objects
void init_game() {
    player.x = 1;
    player.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai.x = WIDTH - 2;
    ai.y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
}

// Function to update the ball's position and check for collisions
void update_ball() {
    ball.x += ball_direction_x;
    ball.y += ball_direction_y;

    // Check collisions with walls
    if (ball.y <= 0 || ball.y >= HEIGHT - 1) {
        ball_direction_y = -ball_direction_y;
    }

    // Check collisions with paddles
    if ((ball.x == player.x + 1 && ball.y >= player.y && ball.y < player.y + PADDLE_HEIGHT) ||
        (ball.x == ai.x - 1 && ball.y >= ai.y && ball.y < ai.y + PADDLE_HEIGHT)) {
        ball_direction_x = -ball_direction_x;
    }

    // Reset ball if it goes out of bounds
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
        ball_direction_x = -ball_direction_x; // Change direction
    }
}

// Function to update the AI's paddle
void update_ai() {
    if (ball.y < ai.y) {
        ai.y -= AI_SPEED;
    } else if (ball.y > ai.y + PADDLE_HEIGHT - 1) {
        ai.y += AI_SPEED;
    }

    // Prevent AI paddle from going out of bounds
    if (ai.y < 0) {
        ai.y = 0;
    }
    if (ai.y > HEIGHT - PADDLE_HEIGHT) {
        ai.y = HEIGHT - PADDLE_HEIGHT;
    }
}

// Function to draw the game state
void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y >= player.y && y < player.y + PADDLE_HEIGHT) {
                printf("H");
            } else if (x == ai.x && y >= ai.y && y < ai.y + PADDLE_HEIGHT) {
                printf("A");
            } else if (x == ball.x && y == ball.y) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");
}

// Main game loop
int main() {
    configure_terminal();
    init_game();

    while (1) {
        draw();
        update_ai();
        update_ball();

        // Player control
        if (kbhit()) {
            int c = getchar();
            if (c == 'w' && player.y > 0) {
                player.y--;
            } else if (c == 's' && player.y < HEIGHT - PADDLE_HEIGHT) {
                player.y++;
            } else if (c == 'q') {
                break; // Quit game
            }
        }

        usleep(100000); // Sleep for a short time
    }

    reset_terminal();
    return 0;
}