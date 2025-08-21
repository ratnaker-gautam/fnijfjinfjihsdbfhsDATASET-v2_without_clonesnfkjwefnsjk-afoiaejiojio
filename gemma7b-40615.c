//Gemma-7B DATASET v1.0 Category: Recursive ; Style: medieval
#include <stdio.h>

void battle(int hero_health, int enemy_health, int hero_damage, int enemy_damage)
{
    int hero_turn = 1;

    // Hero's turn
    if (hero_turn)
    {
        enemy_health -= hero_damage;
        printf("The hero strikes the enemy for %d damage.\n", hero_damage);
    }

    // Enemy's turn
    else
    {
        hero_health -= enemy_damage;
        printf("The enemy strikes the hero for %d damage.\n", enemy_damage);
    }

    // Check if either hero or enemy is still alive
    if (hero_health > 0 && enemy_health > 0)
    {
        // Recursive call to continue the battle
        battle(hero_health, enemy_health, hero_damage, enemy_damage);
    }
    else
    {
        // The battle is over
        if (hero_health <= 0)
        {
            printf("The hero has perished.\n");
        }
        else
        {
            printf("The enemy has perished.\n");
        }
    }
}

int main()
{
    int hero_health = 100;
    int enemy_health = 100;
    int hero_damage = 15;
    int enemy_damage = 12;

    // Start the battle
    battle(hero_health, enemy_health, hero_damage, enemy_damage);

    return 0;
}