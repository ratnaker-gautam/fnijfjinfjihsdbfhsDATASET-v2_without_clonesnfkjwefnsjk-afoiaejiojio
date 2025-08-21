//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>

// Game constants
#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

// Symbols
#define PADDLE_SYMBOL '='
#define BALL_SYMBOL 'O'
#define BRICK_SYMBOL '#'
#define EMPTY_SYMBOL ' '

// Game entities
typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int exists;
} Brick;

// Global variables
Paddle paddle;
Ball ball;
Brick bricks[BRICK_ROWS][BRICK_COLS];
int score = 0;
int game_over = 0;

// Function to initialize the game
void init_game() {
    // Initialize paddle
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 2;

    // Initialize ball
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 3;

    // Initialize bricks
    for (int i = 0; i < BRICK_ROWS; i++)
        for (int j = 0; j < BRICK_COLS; j++)
            bricks[i][j].exists = 1; // All bricks exist at the start
}

// Function to draw the game
void draw_game() {
    system("clear"); // Clear screen
    // Draw top border
    for (int x = 0; x < WIDTH + 2; x++) printf("#");
    printf("\n");

    // Draw game field
    for (int y = 0; y < HEIGHT; y++) {
        printf("#"); // Left border
        for (int x = 0; x < WIDTH; x++) {
            // Check for ball
            if (x == ball.x && y == ball.y) {
                printf("%c", BALL_SYMBOL);
            }
            // Check for paddle
            else if (y == paddle.y && x >= paddle.x && x < paddle.x + PADDLE_WIDTH) {
                printf("%c", PADDLE_SYMBOL);
            }
            // Check for bricks
            else {
                int is_brick = 0;
                for (int i = 0; i < BRICK_ROWS; i++) {
                    if (y == i && bricks[i][x / 4].exists) {
                        printf("%c", BRICK_SYMBOL);
                        is_brick = 1;
                        break;
                    }
                }
                if (!is_brick) {
                    printf("%c", EMPTY_SYMBOL);
                }
            }
        }
        printf("#\n"); // Right border
    }

    // Draw bottom border
    for (int x = 0; x < WIDTH + 2; x++) printf("#");
    printf("\n");

    // Draw score
    printf("Score: %d\n", score);
}

// Function to update the game state
void update_game() {
    // Move ball
    ball.y -= 1; // Move up
    // Ball bouncing logic
    if (ball.x < 0 || ball.x >= WIDTH) {
        ball.x = (ball.x < 0) ? 0 : WIDTH - 1; // Bounce off walls
    }
    if (ball.y < 0) {
        ball.y = 0; // Bounce off the ceiling
    }
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.y -= 1; // Bounce off paddle
        score += 10; // Increment score
    }

    // Check for bricks
    if (ball.y < BRICK_ROWS && bricks[ball.y][ball.x / 4].exists) {
        bricks[ball.y][ball.x / 4].exists = 0; // Destroy brick
        score += 5; // Increment score
        ball.y += 1; // Bounce ball back
    }

    // Game over condition
    if (ball.y >= HEIGHT) game_over = 1;
}

// Get key input without waiting for enter
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int result;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    result = read(STDIN_FILENO, &ch, 1);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    return (result == 1) ? ch : 0;
}

// Main game loop
int main() {
    init_game();

    while (!game_over) {
        draw_game();
        update_game();

        // Get user input
        int ch = kbhit();
        if (ch == 'a' && paddle.x > 0) paddle.x -= 1; // Move left
        else if (ch == 'd' && paddle.x < WIDTH - PADDLE_WIDTH) paddle.x += 1; // Move right

        usleep(100000); // Control the speed of the loop
    }

    printf("Game Over! Your score: %d\n", score);
    return 0;
}