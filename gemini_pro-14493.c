//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Screen dimensions
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

// Paddle dimensions
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 3

// Ball dimensions
#define BALL_SIZE 2

// Number of bricks
#define NUM_BRICKS 50

// Brick dimensions
#define BRICK_WIDTH 8
#define BRICK_HEIGHT 2

// Game state
enum GameState {
    TITLE,
    RUNNING,
    GAME_OVER
};

// Paddle position
int paddle_x, paddle_y;

// Ball position
int ball_x, ball_y;
int ball_dx, ball_dy;

// Brick positions
int bricks[NUM_BRICKS][2];

// Game state
enum GameState state;

// Initialize the game
void init_game() {
    // Initialize the paddle
    paddle_x = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle_y = SCREEN_HEIGHT - PADDLE_HEIGHT;

    // Initialize the ball
    ball_x = SCREEN_WIDTH / 2 - BALL_SIZE / 2;
    ball_y = SCREEN_HEIGHT / 2 - BALL_SIZE / 2;
    ball_dx = 1;
    ball_dy = 1;

    // Initialize the bricks
    srand(time(NULL));
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i][0] = rand() % (SCREEN_WIDTH - BRICK_WIDTH);
        bricks[i][1] = rand() % (SCREEN_HEIGHT / 2 - BRICK_HEIGHT);
    }

    // Initialize the game state
    state = TITLE;
}

// Draw the screen
void draw_screen() {
    // Clear the screen
    printf("\033[2J\033[H");

    // Draw the title screen
    if (state == TITLE) {
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n");
        printf("              _____  _             _   _     _  _       _             _   _     _           _  _     _  _     _ \n");
        printf("             |  __ \| |           | | | |   | || |     | |           | | | |   | |         | || |   | || |   | | \n");
        printf("             | |__) | | __   ___  | | | | __| || | ___  | | __   ___  | | | | __| | ___  ___ | || | __| || | __| | \n");
        printf("             |  ___/| |/ _ \\ / _ \\ | | | |/ _` || |/ _ \\ | |/ _ \\ / _ \\ | | | |/ _` |/ _ \\/ _ \\| || |/ _` || |/ _` | \n");
        printf("             | |    | | (_) |  __/ |_| | | (_| || | (_) || | (_) |  __/ |_| | | (_| |  __/  __/| || | (_) || | (_) | \n");
        printf("             |_|    |_|\\___/ \\___|\\___/|_|\\__,_||_|\___/ |_|\___/ \\___|\\___/|_|\__,_|\\___|\\___||_||_|\__,_||_|\___/                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   \n");
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
        printf("              _            _                    __         __ _ \n");
        printf("             | |          | |                  / _|       / _| | \n");
        printf("   ___  __ _  | | __   ___  | |__   ___ _   _  | |_ ___  | |_ | | ___ \n");
        printf("  / __|/ _` | | |/ _ \\ / _ \\ | '_ \\ / _ \\ | | | |  _/ _ \\ |  _| |/ _ \\ \n");
        printf(" | (__| (_| | | | (_) | (_) || | | |  __/ |_| | || ||  __/ | || |  __/ \n");
        printf("  \\___|\__,_| |_|\___/ \___/ |_| |_|\___|\__, | |_| \___| |_| |_|\___|       ");
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
        printf("Press any key to start...");
        return;
    }

    // Draw the paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        printf("%c", '=');
    }
    printf("\n");

    // Draw the ball
    for (int i = 0; i < BALL_SIZE; i++) {
        for (int j = 0; j < BALL_SIZE; j++) {
            printf("O");
        }
        printf("\n");
    }

    // Draw the bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i][0] > 0 && bricks[i][1] > 0) {
            for (int j = 0; j < BRICK_WIDTH; j++) {
                printf("=");
            }
            printf("\n");
        }
    }
}

// Update the game logic
void update_game() {
    // Move the ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check if the ball has hit the left or right wall
    if (ball_x < 0 || ball_x > SCREEN_WIDTH - BALL_SIZE) {
        ball_dx *= -1;
    }

    // Check if the ball has hit the top wall
    if (ball_y < 0) {
        ball_dy *= -1;
    }

    // Check if the ball has hit the bottom wall
    if (ball_y > SCREEN_HEIGHT - BALL_SIZE) {
        state = GAME_OVER;
    }

    // Check if the ball has hit the paddle
    if (ball_x >= paddle_x && ball_x <= paddle_x + PADDLE_WIDTH &&
        ball_y >= paddle_y && ball_y <= paddle_y + PADDLE_HEIGHT) {
        ball_dy *= -1;
    }

    // Check if the ball has hit any bricks
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i][0] > 0 && bricks[i][1] > 0) {
            if (ball_x >= bricks[i][0] && ball_x <= bricks[i][0] + BRICK_WIDTH &&
                ball_y >= bricks[i][1] && ball_y <= bricks[i][1] + BRICK_HEIGHT) {
                ball_dy *= -1;
                bricks[i][0] = 0;
                bricks[i][1] = 0;
            }
        }
    }

    // Check if the player has won
    int num_bricks_remaining = 0;
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i][0] > 0 && bricks[i][1] > 0) {
            num_bricks_remaining++;
        }
    }
    if (num_bricks_remaining == 0) {
        state = GAME_OVER;
    }
}

// Handle keyboard input
void handle_input() {
    char c = getchar();

    if (c == 'a') {
        paddle_x--;
    } else if (c == 'd') {
        paddle_x++;
    }
}

// Main game loop
int main() {
    init_game();

    while (state != GAME_OVER) {
        draw_screen();
        update_game();
        handle_input();
    }

    printf("Game over!\n");
    return 0;
}