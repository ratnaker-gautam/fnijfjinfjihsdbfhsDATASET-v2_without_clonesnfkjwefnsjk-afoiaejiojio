//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    printf("Welcome to the Enchanted Forest!\n");

    // Create a fictional world with a hero, a dragon, and a wizard.
    int hero_health = 100;
    int dragon_health = 50;
    int wizard_health = 20;

    // Loop until the hero's health is depleted.
    while (hero_health > 0)
    {
        // Display the hero's health.
        printf("Hero's health: %d\n", hero_health);

        // Display the dragon's health.
        printf("Dragon's health: %d\n", dragon_health);

        // Display the wizard's health.
        printf("Wizard's health: %d\n", wizard_health);

        // Attack the dragon.
        int attack_damage = rand() % 10 + 1;
        dragon_health -= attack_damage;

        // If the dragon is dead, the hero wins.
        if (dragon_health <= 0)
        {
            printf("You have defeated the dragon! You are a hero!\n");
            break;
        }

        // Attack the wizard.
        attack_damage = rand() % 10 + 1;
        wizard_health -= attack_damage;

        // If the wizard is dead, the hero wins.
        if (wizard_health <= 0)
        {
            printf("You have defeated the wizard! You are a hero!\n");
            break;
        }

        // Rest.
        sleep(1);
    }

    // If the hero's health is depleted, the hero is dead.
    printf("You have been defeated by the dragon and wizard. Game over.\n");

    return 0;
}