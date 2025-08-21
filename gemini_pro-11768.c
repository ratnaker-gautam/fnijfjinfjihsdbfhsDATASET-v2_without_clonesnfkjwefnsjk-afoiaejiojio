//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Initialize the game board
    char board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // Initialize the ball and paddles
    int ballX = WIDTH / 2;
    int ballY = HEIGHT / 2;
    int ballDX = 1;
    int ballDY = 1;
    int paddle1Y = HEIGHT / 2;
    int paddle2Y = HEIGHT / 2;

    // Initialize the game state
    int player1Score = 0;
    int player2Score = 0;
    int gameOver = 0;

    // Set up the terminal
    struct termios oldTerm, newTerm;
    tcgetattr(STDIN_FILENO, &oldTerm);
    newTerm = oldTerm;
    newTerm.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newTerm);

    // Main game loop
    while (!gameOver) {
        // Clear the screen
        printf("\033[2J");

        // Draw the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }

        // Update the ball position
        ballX += ballDX;
        ballY += ballDY;

        // Check for collisions with the walls
        if (ballX <= 0 || ballX >= WIDTH - 1) {
            ballDX *= -1;
        }
        if (ballY <= 0 || ballY >= HEIGHT - 1) {
            ballDY *= -1;
        }

        // Check for collisions with the paddles
        if (ballX == 0 && ballY >= paddle1Y && ballY <= paddle1Y + 4) {
            ballDX *= -1;
        }
        if (ballX == WIDTH - 1 && ballY >= paddle2Y && ballY <= paddle2Y + 4) {
            ballDX *= -1;
        }

        // Check for a goal
        if (ballX == 0) {
            player2Score++;
            ballX = WIDTH / 2;
            ballY = HEIGHT / 2;
            ballDX = 1;
            ballDY = 1;
        }
        if (ballX == WIDTH - 1) {
            player1Score++;
            ballX = WIDTH / 2;
            ballY = HEIGHT / 2;
            ballDX = -1;
            ballDY = -1;
        }

        // Update the paddle positions
        char keypress = getchar();
        switch (keypress) {
            case 'w':
                paddle1Y--;
                break;
            case 's':
                paddle1Y++;
                break;
            case 'k':
                paddle2Y--;
                break;
            case 'j':
                paddle2Y++;
                break;
        }

        // AI opponent
        if (ballDX == 1 && ballY < paddle2Y + 2) {
            paddle2Y--;
        } else if (ballDX == 1 && ballY > paddle2Y + 2) {
            paddle2Y++;
        }

        // Check for game over
        if (player1Score == 10 || player2Score == 10) {
            gameOver = 1;
        }

        // Sleep for a bit
        usleep(10000);
    }

    // Clean up the terminal
    tcsetattr(STDIN_FILENO, TCSANOW, &oldTerm);

    // Print the final score
    printf("Player 1: %d\nPlayer 2: %d\n", player1Score, player2Score);

    return 0;
}