//Gemma-7B DATASET v1.0 Category: Arithmetic ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int knight_hp = 100;
    int dragon_hp = 200;
    int battle_round = 1;

    while (knight_hp > 0 && dragon_hp > 0)
    {
        // Attack roll
        int attack_roll = rand() % 20 + 1;

        // Damage calculation
        int damage = attack_roll * knight_hp / dragon_hp;

        // Dragon's defense
        int defense = rand() % 10 + 1;

        // Damage reduction
        damage -= defense;

        // Dragon's health reduction
        dragon_hp -= damage;

        // Round increment
        battle_round++;

        // Print round information
        printf("Round %d: ", battle_round);
        printf("Knight's attack: %d", attack_roll);
        printf(", Damage: %d", damage);
        printf(", Defense: %d", defense);
        printf(", Dragon's health: %d", dragon_hp);
        printf("\n");
    }

    // Game over
    if (knight_hp <= 0)
    {
        printf("The knight has been defeated. Game over!");
    }
    else if (dragon_hp <= 0)
    {
        printf("The dragon has been slain. You win!");
    }

    return 0;
}