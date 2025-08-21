//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    // Initialize the game
    int paddle1_x = 100;
    int paddle2_x = 100;
    int paddle1_y = 200;
    int paddle2_y = 200;
    int ball_x = 500;
    int ball_y = 200;
    int score1 = 0;
    int score2 = 0;
    
    // Main game loop
    while (1) {
        // Update positions
        ball_x += (rand() % 2) - 1;
        ball_y += (rand() % 2) - 1;
        paddle1_x += (rand() % 2) - 1;
        paddle2_x += (rand() % 2) - 1;
        
        // Check collisions
        if (ball_x < 0 || ball_x > 600) {
            ball_x = 500;
        }
        if (ball_y < 0 || ball_y > 400) {
            ball_y = 200;
        }
        if (paddle1_x < 0 || paddle1_x > 600) {
            paddle1_x = 100;
        }
        if (paddle2_x < 0 || paddle2_x > 600) {
            paddle2_x = 100;
        }
        
        // Update scores
        if (ball_y < paddle1_y) {
            ball_y += 20;
            score1++;
        }
        if (ball_y > paddle1_y) {
            ball_y -= 20;
        }
        if (ball_y < paddle2_y) {
            ball_y += 20;
            score2++;
        }
        if (ball_y > paddle2_y) {
            ball_y -= 20;
        }
        
        // Update display
        printf("Paddle 1 (X: %d, Y: %d)\n", paddle1_x, paddle1_y);
        printf("Paddle 2 (X: %d, Y: %d)\n", paddle2_x, paddle2_y);
        printf("Ball (X: %d, Y: %d)\n", ball_x, ball_y);
        printf("Score 1: %d, Score 2: %d\n", score1, score2);
        printf("\n");
        
        // Check for game over
        if (score1 == 11 || score2 == 11) {
            break;
        }
    }
    
    // Print winner
    if (score1 > score2) {
        printf("Congratulations! You win!\n");
    } else if (score2 > score1) {
        printf("You lose. Better luck next time.\n");
    } else {
        printf("It's a tie!\n");
    }
    
    return 0;
}