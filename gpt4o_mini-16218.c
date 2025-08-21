//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_CHAR 'O'
#define PADDLE_CHAR '#'
#define AI_SPEED 1
#define PLAYER_SPEED 1

int ball_x, ball_y, ball_dx, ball_dy;
int player_y, ai_y;

void setup() {
    // Initial positions and direction of the ball
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dx = 1; // Ball direction x
    ball_dy = 1; // Ball direction y

    // Initial paddle positions
    player_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    ai_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
}

void draw() {
    system("clear");
    for (int h = 0; h < HEIGHT; h++) {
        for (int w = 0; w < WIDTH; w++) {
            // Draw borders
            if (w == 0 || w == WIDTH - 1) {
                printf("#");
            } 
            else if (w == ball_x && h == ball_y) {
                printf("%c", BALL_CHAR);
            } 
            else if (w == 1 && h >= player_y && h < player_y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR); // Player's paddle
            } 
            else if (w == WIDTH - 2 && h >= ai_y && h < ai_y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_CHAR); // AI's paddle
            } 
            else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Bounce off top and bottom walls
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) {
        ball_dy *= -1;
    }

    // Bounce off paddles
    if (ball_x == 1 && ball_y >= player_y && ball_y < player_y + PADDLE_HEIGHT) {
        ball_dx *= -1;
    } 
    else if (ball_x == WIDTH - 2 && ball_y >= ai_y && ball_y < ai_y + PADDLE_HEIGHT) {
        ball_dx *= -1;
    }

    // Ball goes out of bounds - reset
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        setup(); // Reset game
    }
}

void update_ai() {
    if (ball_y < ai_y) {
        ai_y -= AI_SPEED; // Move AI paddle up
    } else if (ball_y > ai_y + PADDLE_HEIGHT - 1) {
        ai_y += AI_SPEED; // Move AI paddle down
    }

    // Keep AI paddle in bounds
    if (ai_y < 0) {
        ai_y = 0;
    } else if (ai_y > HEIGHT - PADDLE_HEIGHT) {
        ai_y = HEIGHT - PADDLE_HEIGHT;
    }
}

// Function to read input without blocking
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int r;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    r = read(STDIN_FILENO, &ch, 1);

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (r == 1) {
        return ch;
    }

    return 0;
}

void control_player() {
    int input = kbhit();
    if (input == 'w' && player_y > 0) {
        player_y -= PLAYER_SPEED; // Move player paddle up
    } else if (input == 's' && player_y < HEIGHT - PADDLE_HEIGHT) {
        player_y += PLAYER_SPEED; // Move player paddle down
    }
}

int main() {
    setup();
    while (1) {
        control_player();
        update_ball();
        update_ai();
        draw();
        usleep(100000); // Sleep for a while to control game speed
    }
    return 0;
}