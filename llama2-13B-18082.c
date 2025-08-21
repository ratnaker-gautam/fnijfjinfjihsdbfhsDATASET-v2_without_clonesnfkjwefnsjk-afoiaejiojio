//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SCORE 100
#define SPEED_UP 2

// Game variables
int score = 0;
int speed = 1;

// Game functions
void game_start();
void game_loop();
void update_score();
void print_score();

int main() {
    srand(time(NULL));
    game_start();
    return 0;
}

void game_start() {
    printf("Welcome to Happy Runner!\n");
    printf("Your goal is to collect as many smiley faces as possible within 10 seconds.\n");
    printf("Press Enter to start...\n");
    getchar();
}

void game_loop() {
    int key;
    printf(" press any key to continue...");
    key = getchar();

    // Update score
    update_score();

    // Print score
    print_score();

    // Check for game over
    if (key == '\n') {
        game_over();
    }
}

void update_score() {
    int random_smiley = rand() % 10;
    score += random_smiley;
}

void print_score() {
    printf("Score: %d\n", score);
}

void game_over() {
    printf("Game over! You scored %d smiley faces.\n", score);
    printf("Would you like to play again? (y/n)");
    char play_again = getchar();

    if (play_again == 'y') {
        game_start();
    } else {
        printf("Thanks for playing! \n");
        exit(0);
    }
}