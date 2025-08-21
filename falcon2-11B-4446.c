//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    // Initialize the table game
    int table[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            table[i][j] = rand() % 100;
        }
    }

    // Display the table game
    printf("Table Game: \n");
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }

    // Play the game
    int player_score = 0;
    int computer_score = 0;

    while (1) {
        int player_choice = rand() % 100;
        int computer_choice = rand() % 100;

        // Display player's choice
        printf("Player's choice: %d \n", player_choice);

        // Check if player's choice is equal to computer's choice
        if (player_choice == computer_choice) {
            printf("It's a tie!\n");
            continue;
        }

        // Check if player's choice is greater than computer's choice
        if (player_choice > computer_choice) {
            player_score++;
            printf("Player wins!\n");
        }
        // Check if computer's choice is greater than player's choice
        else {
            computer_score++;
            printf("Computer wins!\n");
        }

        // Check if there's a winner
        if (player_score >= 5 || computer_score >= 5) {
            break;
        }
    }

    // Display the final scores
    printf("Player's score: %d \n", player_score);
    printf("Computer's score: %d \n", computer_score);

    // Exit the game
    return 0;
}