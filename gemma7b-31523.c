//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENEMY_COUNT 10

typedef struct Enemy
{
    char name[20];
    int health;
    int attack;
    int defense;
} Enemy;

void battle(Enemy *enemy)
{
    printf("You are battling %s.\n", enemy->name);

    while (enemy->health > 0)
    {
        int damage = rand() % enemy->attack + enemy->defense;
        enemy->health -= damage;

        printf("%s has taken %d damage.\n", enemy->name, damage);

        if (enemy->health <= 0)
        {
            printf("You have defeated %s.\n", enemy->name);
        }
    }

    printf("You have slain %s.\n", enemy->name);
}

int main()
{
    Enemy enemies[MAX_ENEMY_COUNT];

    for (int i = 0; i < MAX_ENEMY_COUNT; i++)
    {
        enemies[i].name[0] = 'A' + i;
        enemies[i].health = rand() % 100 + 10;
        enemies[i].attack = rand() % 20 + 5;
        enemies[i].defense = rand() % 15 + 3;
    }

    for (int i = 0; i < MAX_ENEMY_COUNT; i++)
    {
        battle(&enemies[i]);
    }

    return 0;
}