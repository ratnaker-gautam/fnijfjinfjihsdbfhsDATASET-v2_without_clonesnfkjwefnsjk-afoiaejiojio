//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

void battle(int hero_health, int monster_health)
{
    // Attack and defend rolls
    int attack_roll = rand() % 20 + 1;
    int defend_roll = rand() % 20 + 1;

    // Calculate damage
    int damage = attack_roll - defend_roll;

    // Subtract damage from monster health
    monster_health -= damage;

    // Check if monster is dead
    if (monster_health <= 0)
    {
        printf("The monster is dead.\n");
    }
    else
    {
        printf("The monster is still alive.\n");
    }

    // Hero health update
    hero_health += damage / 2;

    // Check if hero is dead
    if (hero_health <= 0)
    {
        printf("The hero is dead.\n");
    }
    else
    {
        printf("The hero is alive.\n");
    }
}

int main()
{
    // Hero and monster health
    int hero_health = 100;
    int monster_health = 100;

    // Battle loop
    while (hero_health > 0 && monster_health > 0)
    {
        battle(hero_health, monster_health);
    }

    // Game over
    printf("The battle is over.\n");

    return 0;
}