//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to roll a die
int roll_die() {
    return (rand() % 6) + 1;
}

// Function to play the game
int play_game() {
    // Initialize variables
    int score = 0;
    int num_rolls = 0;
    int num_rolls_to_win = 5;
    int current_roll = 0;
    int current_score = 0;
    int num_winners = 0;
    
    // Roll the die until the score is greater than or equal to 100
    while (current_score < 100) {
        // Roll the die
        current_roll = roll_die();
        
        // Add the score to the current score
        current_score += current_roll;
        
        // Increment the number of rolls
        num_rolls++;
        
        // Check if the score is greater than or equal to 100
        if (current_score >= 100) {
            // Increment the number of winners
            num_winners++;
            
            // Reset the score and number of rolls
            score += current_score;
            num_rolls = 0;
        }
    }
    
    // Print the results
    printf("Game Over!\n");
    printf("Score: %d\n", score);
    printf("Number of Rolls: %d\n", num_rolls);
    printf("Number of Winners: %d\n", num_winners);
    
    return score;
}

int main() {
    // Play the game
    int score = play_game();
    
    // Print the score
    printf("Your score is: %d\n", score);
    
    return 0;
}