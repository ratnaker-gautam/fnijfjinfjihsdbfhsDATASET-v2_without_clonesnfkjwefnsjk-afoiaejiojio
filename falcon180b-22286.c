//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a message with a delay
void delay_print(char* message) {
    for (int i = 0; message[i]!= '\0'; i++) {
        printf("%c", message[i]);
        fflush(stdout);
        usleep(100000);
    }
}

// Main function
int main() {
    // Set the seed for random number generation
    srand(time(NULL));

    // Initialize variables
    int player_health = 100;
    int enemy_health = rand_num(50, 150);
    int player_attack = rand_num(10, 30);
    int enemy_attack = rand_num(20, 50);

    // Welcome message
    printf("Welcome to the Space Adventure!\n");
    delay_print("Press enter to begin... ");
    getchar();

    // Game loop
    while (player_health > 0 && enemy_health > 0) {
        // Player attack
        printf("\nYou attack the enemy with %d damage!\n", player_attack);
        enemy_health -= player_attack;

        // Check if enemy is defeated
        if (enemy_health <= 0) {
            printf("\nYou have defeated the enemy!\n");
            break;
        }

        // Enemy attack
        printf("\nThe enemy attacks you with %d damage!\n", enemy_attack);
        player_health -= enemy_attack;

        // Check if player is defeated
        if (player_health <= 0) {
            printf("\nYou have been defeated by the enemy!\n");
            return 0;
        }
    }

    // End message
    if (player_health > 0) {
        printf("\nYou have won the Space Adventure!\n");
    } else {
        printf("\nYou have lost the Space Adventure...\n");
    }

    return 0;
}