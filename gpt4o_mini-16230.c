//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

char game_area[HEIGHT][WIDTH];
int paddle_position;
int ball_x, ball_y;
int ball_dir_x, ball_dir_y;
int score = 0;

void init_game() {
    // Initialize the game area
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i < BRICK_ROWS && j % 5 == 0) {
                game_area[i][j] = '#'; // Brick representation
            } else if (i == HEIGHT - 1) {
                game_area[i][j] = ' '; // Empty space for paddle row
            } else {
                game_area[i][j] = ' '; // Empty space
            }
        }
    }
    
    paddle_position = (WIDTH - PADDLE_WIDTH) / 2;
    ball_x = WIDTH / 2;
    ball_y = HEIGHT - 2;
    ball_dir_x = 1;  // Moving right
    ball_dir_y = -1; // Moving upwards
}

void draw_game() {
    system("clear"); // Clear console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j >= paddle_position && j < paddle_position + PADDLE_WIDTH) {
                printf("_"); // Paddle representation
            } else {
                printf("%c", game_area[i][j]);
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_game() {
    // Update ball position
    ball_x += ball_dir_x;
    ball_y += ball_dir_y;
    
    // Check for collision with walls
    if (ball_x <= 0 || ball_x >= WIDTH - 1) {
        ball_dir_x *= -1; // Reverse direction
    }
    if (ball_y <= 0) {
        ball_dir_y *= -1; // Reverse direction
    }
    
    // Check for collision with paddle
    if (ball_y == HEIGHT - 2 && ball_x >= paddle_position && ball_x < paddle_position + PADDLE_WIDTH) {
        ball_dir_y *= -1; // Reverse direction
    }
    
    // Check for hitting the bottom wall
    if (ball_y >= HEIGHT) {
        printf("Game Over! Final Score: %d\n", score);
        exit(0);
    }
    
    // Check for collisions with bricks
    if (ball_y < BRICK_ROWS) {
        if (game_area[ball_y][ball_x] == '#') {
            game_area[ball_y][ball_x] = ' '; // Destroy the brick
            ball_dir_y *= -1; // Reverse ball direction
            score += 10; // Increase score
        }
    }
}

int main() {
    init_game();
    
    while (1) {
        draw_game();
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && paddle_position > 0) {
                paddle_position--; // Move paddle left
            } else if (ch == 'd' && paddle_position < WIDTH - PADDLE_WIDTH) {
                paddle_position++; // Move paddle right
            }
        }
        
        update_game();
        usleep(50000); // Control the game speed
    }
    
    return 0;
}