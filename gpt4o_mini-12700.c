//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define BOARD_WIDTH 40
#define BOARD_HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char board[BOARD_HEIGHT][BOARD_WIDTH];
int paddle_x, ball_x, ball_y, ball_dir_x, ball_dir_y;
int score, game_over;

void setup_board() {
    for (int i = 0; i < BOARD_HEIGHT; i++)
        for (int j = 0; j < BOARD_WIDTH; j++)
            board[i][j] = ' ';
    
    // Create bricks
    int brick_index = 0;
    for (int i = 1; i <= BRICK_ROWS; i++) {
        for (int j = 1; j < BRICK_COLS - 1; j++) {
            if (rand() % 10 < 8) { // 80% chance to place a brick
                board[i][j * 4] = '#';
                brick_index++;
            }
        }
    }

    // Paddle position
    paddle_x = (BOARD_WIDTH - PADDLE_WIDTH) / 2;
    
    // Ball position
    ball_x = BOARD_WIDTH / 2;
    ball_y = BOARD_HEIGHT - 3;
    ball_dir_x = 1;
    ball_dir_y = -1;
    
    score = 0;
    game_over = 0;
}

void draw_board() {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++)
            putchar(board[i][j]);
        putchar('\n');
    }
    printf("Score: %d\n", score);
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
    return (ch != EOF) ? ch : -1;
}

void move_paddle(int direction) {
    if (direction == 1 && paddle_x < BOARD_WIDTH - PADDLE_WIDTH - 1) {
        paddle_x++;
    } else if (direction == -1 && paddle_x > 0) {
        paddle_x--;
    }
}

void update_ball() {
    // Move ball
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;

    // Ball collision with walls
    if (ball_x <= 0 || ball_x >= BOARD_WIDTH - 1) {
        ball_dir_x *= -1; // Reverse direction on horizontal wall
    }
    if (ball_y <= 0) {
        ball_dir_y *= -1; // Reverse direction on top wall
    } else if (ball_y >= BOARD_HEIGHT - 1) {
        game_over = 1; // Game over
    }

    // Ball collision with paddle
    if (ball_y == BOARD_HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + PADDLE_WIDTH) {
        ball_dir_y *= -1; // Bounce off paddle
        score++;
        if (score % 10 == 0) {
            ball_dir_x += (ball_dir_x > 0) ? 1 : -1; // Speed up every 10 points
        }
    }
    
    // Ball collision with bricks
    if (board[ball_y][ball_x] == '#') {
        board[ball_y][ball_x] = ' '; // Clear the brick
        ball_dir_y *= -1; // Bounce back
        score++;
    }
}

int main() {
    srand(time(NULL)); // Seed for random brick pattern
    setup_board();

    while (!game_over) {
        draw_board();
        usleep(100000); // Sleep for a while to control speed
        if (kbhit()) {
            int c = getchar();
            if (c == 'a') move_paddle(-1);
            if (c == 'd') move_paddle(1);
        }
        update_ball();
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}