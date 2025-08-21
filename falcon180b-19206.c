//Falcon-180B DATASET v1.0 Category: Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a random ASCII art figure
void print_ascii_art(int num) {
    switch (num) {
        case 1:
            printf("  ___\n /    \\\n|     |\n|     |\n|___  |\n");
            break;
        case 2:
            printf(" ___\n/   \\\n|   |\n|___|\n");
            break;
        case 3:
            printf(" ___\n/   \\\n|   |\n|   |\n");
            break;
        case 4:
            printf(" ___\n/   \\\n|   |\n|   |\n|   |\n");
            break;
        case 5:
            printf(" ___\n/   \\\n|   |\n|   |\n|   |\n|   |\n");
            break;
        case 6:
            printf(" ___\n/   \\\n|   |\n|   |\n|   |\n|   |\n|   |\n");
            break;
        default:
            printf("Invalid number\n");
            break;
    }
}

// Function to play the game
void play_game() {
    int num_players = rand_num(1, 4); // Random number of players
    int player_score[num_players]; // Array to store each player's score
    int i, j;

    for (i = 0; i < num_players; i++) {
        player_score[i] = 0; // Initialize score to zero
    }

    for (i = 0; i < 10; i++) { // Play 10 rounds
        int round_score = rand_num(1, 6); // Random score for the round
        for (j = 0; j < num_players; j++) {
            printf("Player %d's turn: ", j + 1);
            int dice1 = rand_num(1, 6); // Roll the first dice
            int dice2 = rand_num(1, 6); // Roll the second dice
            int total = dice1 + dice2;

            if (total == round_score) {
                printf("You got a %d! You win this round!\n", round_score);
                player_score[j]++;
            } else if (total > round_score) {
                printf("Sorry, you rolled a %d. Better luck next time.\n", total);
            } else {
                printf("You rolled a %d. Nice try!\n", total);
            }
        }
    }

    printf("\nGame over!\n");
    for (i = 0; i < num_players; i++) {
        printf("Player %d's final score: %d\n", i + 1, player_score[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time
    play_game();
    return 0;
}