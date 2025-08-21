//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define PADDLE_WIDTH 1
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'

typedef struct {
    int x, y;
} Point;

Point ball;
Point ball_direction;
int player_paddle_y;
int ai_paddle_y;

// Function to get user input in a non-blocking way
int kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON|ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

// Function to initialize the game
void init_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball_direction.x = 1;  // Ball moves to the right
    ball_direction.y = 1;  // Ball moves down
    player_paddle_y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    ai_paddle_y = player_paddle_y;
}

// Function to draw the game area
void draw_game() {
    printf("\033[H\033[J");  // Clear the screen
    for (int y = 0; y <= HEIGHT; y++) {
        for (int x = 0; x <= WIDTH; x++) {
            if (y == 0 || y == HEIGHT) {
                printf("-");
            } else if (x == ball.x && y == ball.y) {
                printf("%c", BALL_SYMBOL);
            } else if (x == 1 && y >= player_paddle_y && y < player_paddle_y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_SYMBOL);
            } else if (x == WIDTH - 2 && y >= ai_paddle_y && y < ai_paddle_y + PADDLE_HEIGHT) {
                printf("%c", PADDLE_SYMBOL);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to update the game state
void update_game() {
    // Move the ball
    ball.x += ball_direction.x;
    ball.y += ball_direction.y;

    // Check for collision with top/bottom walls
    if (ball.y <= 1 || ball.y >= HEIGHT - 1) {
        ball_direction.y *= -1;  // Reverse the vertical direction
    }

    // Check for collision with paddles
    if (ball.x == 2 && ball.y >= player_paddle_y && ball.y < player_paddle_y + PADDLE_HEIGHT) {
        ball_direction.x *= -1;  // Reverse the horizontal direction
    }
    if (ball.x == WIDTH - 3 && ball.y >= ai_paddle_y && ball.y < ai_paddle_y + PADDLE_HEIGHT) {
        ball_direction.x *= -1;  // Reverse the horizontal direction
    }

    // Check for scoring
    if (ball.x < 1 || ball.x > WIDTH - 2) {
        init_game();  // Reset the game
    }

    // Simple AI movement
    if (ball.y < ai_paddle_y) {
        ai_paddle_y--;
    } else if (ball.y >= ai_paddle_y + PADDLE_HEIGHT) {
        ai_paddle_y++;
    }

    // Ensure AI paddle stays within bounds
    if (ai_paddle_y < 1) ai_paddle_y = 1;
    if (ai_paddle_y > HEIGHT - PADDLE_HEIGHT - 1) ai_paddle_y = HEIGHT - PADDLE_HEIGHT - 1;
}

// Function to handle player input
void handle_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'w' && player_paddle_y > 1) {
            player_paddle_y--;
        } else if (ch == 's' && player_paddle_y < HEIGHT - PADDLE_HEIGHT - 1) {
            player_paddle_y++;
        }
    }
}

// Main function
int main() {
    init_game();
    while (1) {
        draw_game();
        update_game();
        handle_input();
        usleep(100000);  // Limit frame rate
    }
    return 0;
}