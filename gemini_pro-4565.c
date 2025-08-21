//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: grateful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Screen dimensions
#define SCREEN_WIDTH  80
#define SCREEN_HEIGHT 25

// Player and AI paddle positions
#define PLAYER_PADDLE_X 1
#define AI_PADDLE_X     (SCREEN_WIDTH - 2)
#define PADDLE_HEIGHT    5
#define PADDLE_WIDTH     2

// Ball position and speed
#define BALL_START_X (SCREEN_WIDTH / 2)
#define BALL_START_Y (SCREEN_HEIGHT / 2)
#define BALL_SPEED     5

// Game state
#define GAME_STATE_PLAY 0
#define GAME_STATE_OVER 1

// Function prototypes
void init_game(void);
void update_game(void);
void draw_game(void);
void check_ball_collision(void);
void check_paddle_collision(void);
void move_ai_paddle(void);

// Global variables
int game_state;
int player_paddle_y;
int ai_paddle_y;
int ball_x, ball_y;
int ball_dx, ball_dy;

int main(void) {
    // Initialize the game
    init_game();

    // Game loop
    while (game_state == GAME_STATE_PLAY) {
        // Update the game
        update_game();

        // Draw the game
        draw_game();
    }

    // Game over
    printf("Game over!\n");

    return 0;
}

void init_game(void) {
    // Set the game state to play
    game_state = GAME_STATE_PLAY;

    // Initialize the player and AI paddle positions
    player_paddle_y = (SCREEN_HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    ai_paddle_y = (SCREEN_HEIGHT / 2) - (PADDLE_HEIGHT / 2);

    // Initialize the ball position and speed
    ball_x = BALL_START_X;
    ball_y = BALL_START_Y;
    ball_dx = BALL_SPEED;
    ball_dy = BALL_SPEED;

    // Seed the random number generator
    srand(time(NULL));
}

void update_game(void) {
    // Check for ball collisions
    check_ball_collision();

    // Check for paddle collisions
    check_paddle_collision();

    // Move the AI paddle
    move_ai_paddle();

    // Update the ball position
    ball_x += ball_dx;
    ball_y += ball_dy;
}

void draw_game(void) {
    // Clear the screen
    system("clear");

    // Draw the top border
    for (int i = 0; i < SCREEN_WIDTH; i++) {
        printf("-");
    }
    printf("\n");

    // Draw the game
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        // Draw the left border
        printf("|");

        // Draw the player paddle
        if (i >= player_paddle_y && i < player_paddle_y + PADDLE_HEIGHT) {
            for (int j = 0; j < PADDLE_WIDTH; j++) {
                printf("=");
            }
        } else {
            for (int j = 0; j < PADDLE_WIDTH; j++) {
                printf(" ");
            }
        }

        // Draw the ball
        if (i == ball_y && (ball_x >= PLAYER_PADDLE_X + PADDLE_WIDTH && ball_x <= AI_PADDLE_X)) {
            printf("O");
        } else {
            printf(" ");
        }

        // Draw the AI paddle
        if (i >= ai_paddle_y && i < ai_paddle_y + PADDLE_HEIGHT) {
            for (int j = 0; j < PADDLE_WIDTH; j++) {
                printf("=");
            }
        } else {
            for (int j = 0; j < PADDLE_WIDTH; j++) {
                printf(" ");
            }
        }

        // Draw the right border
        printf("|\n");
    }

    // Draw the bottom border
    for (int i = 0; i < SCREEN_WIDTH; i++) {
        printf("-");
    }
    printf("\n");
}

void check_ball_collision(void) {
    // Check if the ball has hit the left or right wall
    if (ball_x <= PLAYER_PADDLE_X + PADDLE_WIDTH || ball_x >= AI_PADDLE_X) {
        // Reverse the ball's direction
        ball_dx = -ball_dx;
    }

    // Check if the ball has hit the top or bottom wall
    if (ball_y <= 0 || ball_y >= SCREEN_HEIGHT - 1) {
        // Reverse the ball's direction
        ball_dy = -ball_dy;
    }
}

void check_paddle_collision(void) {
    // Check if the ball has hit the player paddle
    if (ball_x == PLAYER_PADDLE_X + PADDLE_WIDTH && ball_y >= player_paddle_y && ball_y < player_paddle_y + PADDLE_HEIGHT) {
        // Reverse the ball's direction
        ball_dx = -ball_dx;
    }

    // Check if the ball has hit the AI paddle
    if (ball_x == AI_PADDLE_X && ball_y >= ai_paddle_y && ball_y < ai_paddle_y + PADDLE_HEIGHT) {
        // Reverse the ball's direction
        ball_dx = -ball_dx;
    }
}

void move_ai_paddle(void) {
    // Move the AI paddle towards the ball
    if (ball_y < ai_paddle_y + (PADDLE_HEIGHT / 2)) {
        ai_paddle_y--;
    } else if (ball_y > ai_paddle_y + (PADDLE_HEIGHT / 2)) {
        ai_paddle_y++;
    }

    // Keep the AI paddle within the screen
    if (ai_paddle_y < 0) {
        ai_paddle_y = 0;
    } else if (ai_paddle_y > SCREEN_HEIGHT - PADDLE_HEIGHT) {
        ai_paddle_y = SCREEN_HEIGHT - PADDLE_HEIGHT;
    }
}