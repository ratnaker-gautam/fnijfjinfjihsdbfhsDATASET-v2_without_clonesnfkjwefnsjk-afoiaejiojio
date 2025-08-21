//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int board[HEIGHT][WIDTH];
int ballx, bally, balldx, balldy;
int paddle_x, paddle_y;
int score;

void init_game() {
    int i, j;

    // Initialize the board
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }

    // Initialize the ball
    ballx = WIDTH / 2;
    bally = HEIGHT - 2;
    balldx = 1;
    balldy = -1;

    // Initialize the paddle
    paddle_x = WIDTH / 2;
    paddle_y = HEIGHT - 1;

    // Initialize the score
    score = 0;
}

void draw_board() {
    int i, j;

    // Draw the top and bottom walls
    for (i = 0; i < WIDTH; i++) {
        board[0][i] = 1;
        board[HEIGHT - 1][i] = 1;
    }

    // Draw the left and right walls
    for (i = 1; i < HEIGHT - 1; i++) {
        board[i][0] = 1;
        board[i][WIDTH - 1] = 1;
    }

    // Draw the paddle
    for (i = paddle_x - 2; i <= paddle_x + 2; i++) {
        board[paddle_y][i] = 1;
    }

    // Draw the ball
    board[bally][ballx] = 1;

    // Print the board to the console
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void update_ball() {
    // Update the ball's position
    ballx += balldx;
    bally += balldy;

    // Check if the ball hit the left or right wall
    if (ballx < 0 || ballx >= WIDTH) {
        balldx = -balldx;
    }

    // Check if the ball hit the top wall
    if (bally < 0) {
        balldy = -balldy;
    }

    // Check if the ball hit the paddle
    if (bally == paddle_y && ballx >= paddle_x - 2 && ballx <= paddle_x + 2) {
        balldy = -balldy;
        score++;
    }

    // Check if the ball hit the bottom wall
    if (bally >= HEIGHT) {
        ballx = WIDTH / 2;
        bally = HEIGHT - 2;
        balldx = 1;
        balldy = -1;
        score = 0;
    }
}

void update_paddle() {
    // Get the input from the user
    char input = getchar();

    // Move the paddle left or right
    if (input == 'a' && paddle_x > 0) {
        paddle_x--;
    } else if (input == 'd' && paddle_x < WIDTH - 1) {
        paddle_x++;
    }
}

int main() {
    // Initialize the game
    init_game();

    // Game loop
    while (1) {
        // Draw the board
        draw_board();

        // Update the ball
        update_ball();

        // Update the paddle
        update_paddle();
    }

    return 0;
}