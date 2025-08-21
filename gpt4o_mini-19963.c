//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: scalable
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1
#define BALL_CHAR 'O'
#define PADDLE_CHAR '|'

// Structure to hold the game state
typedef struct {
    int playerY, opponentY; // Paddles' positions
    int ballY, ballX;       // Ball's position
    int ballDirY, ballDirX; // Ball's direction
} GameState;

// Function prototypes
void initGame(GameState *state);
void drawGame(const GameState *state);
void updateGame(GameState *state);
void movePaddle(int key, GameState *state);
void moveBall(GameState *state);

int main() {
    GameState state;
    int key;

    initscr();              // Initialize ncurses
    noecho();               // Don't echo keystrokes
    cbreak();               // Line buffering disabled, Pass on everything
    keypad(stdscr, TRUE);   // Enable special keys capture
    curs_set(FALSE);        // Hide the cursor

    initGame(&state);

    while (1) {
        drawGame(&state);
        if (state.ballX == 0 || state.ballX == WIDTH - 1) {
            break; // End the game when ball hits the left or right wall
        }

        key = getch(); // Get user input
        movePaddle(key, &state);
        moveBall(&state);
        usleep(50000); // Control the game speed
    }

    endwin(); // End ncurses mode
    return 0;
}

// Initialize the game state
void initGame(GameState *state) {
    state->playerY = HEIGHT / 2 - PADDLE_HEIGHT / 2; // Initial player paddle position
    state->opponentY = HEIGHT / 2 - PADDLE_HEIGHT / 2; // Initial opponent paddle position
    state->ballY = HEIGHT / 2; // Initial ball position
    state->ballX = WIDTH / 2; // Initial ball position
    state->ballDirY = 1;      // Initial ball direction (down)
    state->ballDirX = 1;      // Initial ball direction (right)
}

// Draw the current game state
void drawGame(const GameState *state) {
    clear(); // Clear the screen

    // Draw paddles
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(state->playerY + i, 0, PADDLE_CHAR);
        mvaddch(state->opponentY + i, WIDTH - 1, PADDLE_CHAR);
    }

    // Draw the ball
    mvaddch(state->ballY, state->ballX, BALL_CHAR);

    // Refresh the screen to show changes
    refresh();
}

// Move the player's paddle based on input
void movePaddle(int key, GameState *state) {
    if (key == KEY_UP && state->playerY > 0) {
        state->playerY--;
    } else if (key == KEY_DOWN && state->playerY < HEIGHT - PADDLE_HEIGHT) {
        state->playerY++;
    }
}

// Move the ball and update game state
void moveBall(GameState *state) {
    // Update ball position
    state->ballY += state->ballDirY;
    state->ballX += state->ballDirX;

    // Check for collision with the paddles
    if (state->ballX == 1 && 
        state->ballY >= state->playerY && 
        state->ballY < state->playerY + PADDLE_HEIGHT) {
        state->ballDirX = 1; // Bounce the ball back
    } else if (state->ballX == WIDTH - 2 && 
               state->ballY >= state->opponentY && 
               state->ballY < state->opponentY + PADDLE_HEIGHT) {
        state->ballDirX = -1; // Bounce the ball back
    }

    // Check for upper/lower wall collision
    if (state->ballY == 0 || state->ballY == HEIGHT - 1) {
        state->ballDirY *= -1; // Reverse ball direction
    }

    // Simple AI for opponent paddle
    if (state->ballX > WIDTH / 2) {
        if (state->ballY < state->opponentY) {
            state->opponentY--; // Move up
        } else if (state->ballY > state->opponentY + PADDLE_HEIGHT - 1) {
            state->opponentY++; // Move down
        }
    }
}