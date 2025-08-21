//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    printf("Welcome to the Battle of the Bandits!\n");

    // Create two bandit characters
    char bandit1 = 'A';
    char bandit2 = 'B';

    // Set initial health points
    int health1 = 100;
    int health2 = 100;

    // Define the attack function
    void attack(char attacker, int health)
    {
        printf("%c has attacked! ", attacker);

        // Calculate damage
        int damage = rand() % 20 + 1;

        // Subtract damage from health
        health -= damage;

        // Check if health is below zero
        if (health <= 0)
        {
            printf("%c has been defeated!\n", attacker);
        }
    }

    // Game loop
    while (health1 > 0 && health2 > 0)
    {
        // Choose an action
        char action = getchar();

        // Attack if the action is 'a'
        if (action == 'a')
        {
            attack(bandit1, health2);
        }

        // Defend if the action is 'd'
        else if (action == 'd')
        {
            printf("Bandit %c has defended.\n", bandit2);
        }

        // Parry if the action is 'p'
        else if (action == 'p')
        {
            printf("Bandit %c has parried.\n", bandit2);
        }

        // Display remaining health
        printf("Health of bandit %c: %d\n", bandit1, health1);
        printf("Health of bandit %c: %d\n", bandit2, health2);
    }

    // End game message
    printf("The battle is over. The winner is: ");

    // Check who won
    if (health1 > health2)
    {
        printf("%c\n", bandit1);
    }
    else
    {
        printf("%c\n", bandit2);
    }

    return 0;
}