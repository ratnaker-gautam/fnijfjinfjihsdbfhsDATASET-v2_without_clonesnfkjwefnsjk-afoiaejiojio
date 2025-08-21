//Gemma-7B DATASET v1.0 Category: Error handling ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int player1_health = 100;
    int player2_health = 100;

    // Game loop
    while (player1_health > 0 && player2_health > 0)
    {
        // Player 1's turn
        printf("It's Player 1's turn.\n");

        // Get Player 1's input
        int player1_attack = rand() % 20 + 1;

        // Check if Player 1's attack is valid
        if (player1_attack < 1 || player1_attack > 20)
        {
            printf("Invalid attack. Please try again.\n");
            continue;
        }

        // Calculate damage dealt to Player 2
        int damage = player1_attack - player2_health / 5;

        // Update Player 2's health
        player2_health -= damage;

        // Print damage dealt
        printf("Player 1 has dealt %d damage to Player 2.\n", damage);

        // Player 2's turn
        printf("It's Player 2's turn.\n");

        // Get Player 2's input
        int player2_attack = rand() % 20 + 1;

        // Check if Player 2's attack is valid
        if (player2_attack < 1 || player2_attack > 20)
        {
            printf("Invalid attack. Please try again.\n");
            continue;
        }

        // Calculate damage dealt to Player 1
        damage = player2_attack - player1_health / 5;

        // Update Player 1's health
        player1_health -= damage;

        // Print damage dealt
        printf("Player 2 has dealt %d damage to Player 1.\n", damage);
    }

    // Game over
    printf("Game over! The winner is...");

    // Check if Player 1 won
    if (player1_health <= 0)
    {
        printf("Player 1.\n");
    }

    // Check if Player 2 won
    else if (player2_health <= 0)
    {
        printf("Player 2.\n");
    }

    return 0;
}