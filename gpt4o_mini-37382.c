//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define BLOCK_SIZE 2

// Function declarations
void setup();
void draw();
void input();
void physics();
void cleanup();
int kbhit();
void setup_bricks();
void initialize_game();
void game_loop();
void place_brick(int row, int col);

// Global Variables
char screen[HEIGHT][WIDTH + 1];
int paddle_pos = WIDTH / 2 - 2;
int ball_x, ball_y, ball_dx, ball_dy;
int bricks[BRICK_ROWS][BRICK_COLS];
int score = 0;
int game_running = 1;

int main() {
    setup();
    initialize_game();
    game_loop();
    cleanup();
    return 0;
}

void setup() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~ICANON; // Disable canonical mode
    new_settings.c_lflag &= ~ECHO;   // Disable echoing
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", screen[y]);
    }
    printf("Score: %d\n", score);
}

void input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'q') {
            game_running = 0;
        } else if (ch == 'a' && paddle_pos > 0) {
            paddle_pos--;
        } else if (ch == 'd' && paddle_pos < WIDTH - 4) {
            paddle_pos++;
        }
    }
}

void physics() {
    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dx *= -1;
    }
    if (ball_y <= 0) {
        ball_dy *= -1;
    }
    if (ball_y >= HEIGHT - 1) {
        // Ball falls below the screen
        game_running = 0;
    }

    // Ball collision with paddle
    if (ball_y == HEIGHT - 1 && ball_x >= paddle_pos && ball_x < paddle_pos + BLOCK_SIZE) {
        ball_dy *= -1;
    }

    // Ball collision with bricks
    if (ball_y < BRICK_ROWS && bricks[ball_y][ball_x / 4]) {
        bricks[ball_y][ball_x / 4] = 0; // Remove brick
        ball_dy *= -1; // Reverse ball direction
        score += 10; // Increment score
    }

    // Reset the ball if it falls off the screen
    if (ball_y >= HEIGHT) {
        ball_x = WIDTH / 2;
        ball_y = HEIGHT - 2;
        ball_dx = (rand() % 2 == 0) ? -1 : 1; // Randomize direction
        ball_dy = -1; // Set upward direction
    }
}

void cleanup() {
    struct termios old_settings;
    tcgetattr(STDIN_FILENO, &old_settings);
    old_settings.c_lflag |= ICANON; // Enable canonical mode
    old_settings.c_lflag |= ECHO;    // Enable echoing
    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
    printf("Game Over! Your final score was: %d\n", score);
}

int kbhit() {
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

void setup_bricks() {
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            bricks[r][c] = 1; // Initialize bricks
        }
    }
}

void initialize_game() {
    setup_bricks();
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dx = (rand() % 2 == 0) ? -1 : 1; // Randomize ball direction
    ball_dy = -1; // Initial upward motion
}

void game_loop() {
    while (game_running) {
        // Clear screen
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                screen[y][x] = ' ';
            }
            screen[y][WIDTH] = '\0';
        }

        // Draw Paddle
        for (int i = 0; i < BLOCK_SIZE; i++) {
            screen[HEIGHT - 1][paddle_pos + i] = '#';
        }

        // Draw Ball
        screen[ball_y][ball_x] = 'O';

        // Draw Bricks
        for (int r = 0; r < BRICK_ROWS; r++) {
            for (int c = 0; c < BRICK_COLS; c++) {
                if (bricks[r][c]) {
                    place_brick(r, c);
                }
            }
        }

        // Game Logic
        draw();
        input();
        physics();
        usleep(100000); // Control game speed
    }
}

void place_brick(int row, int col) {
    screen[row][col * 4] = '*'; // Create a simple brick representation
    screen[row][col * 4 + 1] = '*';
    screen[row][col * 4 + 2] = '*';
    screen[row][col * 4 + 3] = '*';
}