//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define PADDLE_Y (HEIGHT - 1)
#define BRICK_ROWS 5
#define BRICK_COLUMNS (WIDTH / 2) // 2 units per brick

// Function to control terminal settings
void initTerminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~ICANON; // Disable canonical mode
    new_settings.c_lflag &= ~ECHO;    // Disable echo
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Reset terminal to default settings
void resetTerminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag |= ICANON; // Enable canonical mode
    new_settings.c_lflag |= ECHO;    // Enable echo
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to check if a key has been pressed
int kbhit() {
    int old_flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, old_flags | O_NONBLOCK);
    int character = getchar();
    fcntl(STDIN_FILENO, F_SETFL, old_flags);
    if(character != EOF) {
        ungetc(character, stdin);
        return 1;
    }
    return 0;
}

// Function to clear the screen
void clearScreen() {
    printf("\033[H\033[J");
}

// Structure for the game state
typedef struct {
    int ballX, ballY;
    int paddleX;
    int score;
    int bricks[BRICK_ROWS][BRICK_COLUMNS];
    int ballDX, ballDY;
} GameState;

void initializeGame(GameState *state) {
    state->ballX = WIDTH / 2;
    state->ballY = HEIGHT / 2;
    state->paddleX = (WIDTH - PADDLE_WIDTH) / 2;
    state->score = 0;
    
    state->ballDX = 1;
    state->ballDY = 1;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            state->bricks[i][j] = 1; // 1 means brick exists
        }
    }
}

void draw(GameState *state) {
    clearScreen();
    
    // Draw bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            if (state->bricks[i][j]) {
                printf("[]");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
    
    for (int i = 0; i < HEIGHT - BRICK_ROWS; i++) {
        printf("\n");
    }
    
    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        printf(i < state->paddleX || i >= state->paddleX + PADDLE_WIDTH ? " " : "=");
    }
    printf("\n");

    // Draw ball
    printf("\033[%d;%dH●\n", state->ballY + 1, state->ballX * 2 + 1);
    printf("Score: %d\n", state->score);
}

void updateGame(GameState *state) {
    state->ballX += state->ballDX;
    state->ballY += state->ballDY;

    if (state->ballX <= 0 || state->ballX >= WIDTH - 1) {
        state->ballDX = -state->ballDX; // Bounce off walls
    }
    if (state->ballY <= 0) {
        state->ballDY = -state->ballDY; // Bounce off top
    }
    
    // Check if the ball hits the paddle
    if (state->ballY == PADDLE_Y && state->ballX >= state->paddleX && state->ballX < state->paddleX + PADDLE_WIDTH) {
        state->ballDY = -state->ballDY;
    }
    
    // Check for brick collision
    if (state->ballY < BRICK_ROWS && state->ballX >= 0 && state->ballX < BRICK_COLUMNS) {
        if (state->bricks[state->ballY][state->ballX]) {
            state->bricks[state->ballY][state->ballX] = 0; // Brick destroyed
            state->ballDY = -state->ballDY;
            state->score += 10; // Increase score
        }
    }
    
    // Check if the ball falls off
    if (state->ballY >= HEIGHT) {
        printf("\nGame Over! Your score: %d\n", state->score);
        exit(0); // End the game
    }
}

int main() {
    GameState state;
    initializeGame(&state);
    initTerminal();

    while (1) {
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a' && state.paddleX > 0) {
                state.paddleX--;
            } else if (ch == 'd' && state.paddleX < WIDTH - PADDLE_WIDTH) {
                state.paddleX++;
            } else if (ch == 'q') {
                break; // Quit game
            }
        }
        
        updateGame(&state);
        draw(&state);
        usleep(50000); // Adjust game speed
    }

    resetTerminal();
    return 0;
}