//GEMINI-pro DATASET v1.0 Category: Educational ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to play a game of rock, paper, scissors against the computer
void play_game() {
    // Get the user's choice
    printf("Choose rock, paper, or scissors (r/p/s): ");
    char choice = getchar();

    // Get the computer's choice
    int computer_choice = rand_int(0, 2);
    char computer_choice_str[10];
    switch (computer_choice) {
        case 0:
            strcpy(computer_choice_str, "rock");
            break;
        case 1:
            strcpy(computer_choice_str, "paper");
            break;
        case 2:
            strcpy(computer_choice_str, "scissors");
            break;
    }

    // Determine the winner
    int winner = -1;  // -1 for tie, 0 for user, 1 for computer
    if (choice == 'r' && computer_choice == 2) {
        winner = 0;
    } else if (choice == 'p' && computer_choice == 0) {
        winner = 0;
    } else if (choice == 's' && computer_choice == 1) {
        winner = 0;
    } else if (computer_choice == 2 && choice == 's') {
        winner = 1;
    } else if (computer_choice == 0 && choice == 'p') {
        winner = 1;
    } else if (computer_choice == 1 && choice == 'r') {
        winner = 1;
    }

    // Print the results
    printf("You chose %c, the computer chose %s\n", choice, computer_choice_str);
    if (winner == 0) {
        printf("You win!\n\n");
    } else if (winner == 1) {
        printf("The computer wins!\n\n");
    } else {
        printf("It's a tie!\n\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play the game
    while (1) {
        play_game();

        // Ask the user if they want to play again
        printf("Play again? (y/n): ");
        char again = getchar();
        if (again == 'n') {
            break;
        }
    }

    return 0;
}