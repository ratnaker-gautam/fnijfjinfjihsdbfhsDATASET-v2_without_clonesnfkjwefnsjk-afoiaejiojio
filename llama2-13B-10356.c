//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Game variables
const char *game_name = "Crazy Candy Cave";
int score = 0;
int lives = 3;
int candy_count = 0;

// Game functions
void game_loop();
void draw_game_board();
void handle_user_input();
void update_game_state();

int main() {
    // Initialize game variables
    srand(time(NULL));
    game_loop();
    return 0;
}

void game_loop() {
    // Draw game board
    draw_game_board();

    // Handle user input
    handle_user_input();

    // Update game state
    update_game_state();

    // Check for game over
    if (lives <= 0) {
        printf("Game Over! You scored %d points.\n", score);
        return 0;
    }

    // Wait for next frame
    sleep(1);
}

void draw_game_board() {
    // Clear screen
    system("cls");

    // Print game board
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf(" ");
        }
        printf("\n");
    }

    // Print score and lives
    printf("Score: %d\nLives: %d\n", score, lives);
}

void handle_user_input() {
    // Get user input
    char input = getchar();

    // Update game state based on input
    if (input == 'w') {
        // Move up
        candy_count++;
    } else if (input == 's') {
        // Move down
        candy_count--;
    } else if (input == 'l') {
        // Move left
        candy_count -= WIDTH;
    } else if (input == 'r') {
        // Move right
        candy_count += WIDTH;
    }

    // Check for collisions
    if (candy_count < 0) {
        lives--;
        candy_count = 0;
    } else if (candy_count >= WIDTH * HEIGHT) {
        score++;
        candy_count = 0;
    }
}

void update_game_state() {
    // Update score and lives based on game state
    score += candy_count;
    lives -= candy_count;
    candy_count = 0;
}