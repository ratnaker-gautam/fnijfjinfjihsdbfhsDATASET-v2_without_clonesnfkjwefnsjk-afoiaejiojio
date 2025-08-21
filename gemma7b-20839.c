//Gemma-7B DATASET v1.0 Category: Educational ; Style: post-apocalyptic
#include <stdio.h>

int main()
{
    // Define variables
    int water_supplies = 10;
    int food_supplies = 8;
    int shelter_strength = 6;
    int enemy_strength = 4;

    // Attack and defend loop
    while (water_supplies > 0 && food_supplies > 0 && shelter_strength > 0)
    {
        // Randomly generate an enemy attack
        int attack_type = rand() % 3;

        // Check if the shelter is strong enough to defend
        if (attack_type == 0 && shelter_strength >= enemy_strength)
        {
            // Enemy defeated
            enemy_strength = 0;
            printf("Your shelter is strong and the enemy has been defeated.\n");
        }
        else if (attack_type == 1 && water_supplies >= enemy_strength)
        {
            // Enemy defeated
            enemy_strength = 0;
            printf("Your water supplies are plentiful and the enemy has been defeated.\n");
        }
        else if (attack_type == 2 && food_supplies >= enemy_strength)
        {
            // Enemy defeated
            enemy_strength = 0;
            printf("Your food supplies are ample and the enemy has been defeated.\n");
        }
        else
        {
            // Shelter destroyed, water and food supplies depleted
            water_supplies = 0;
            food_supplies = 0;
            shelter_strength = 0;
            printf("Your shelter has been destroyed and you have run out of water and food supplies. Game Over.\n");
        }

        // Rest and replenish supplies
        sleep(1);
        water_supplies++;
        food_supplies++;
        shelter_strength++;
    }

    return 0;
}