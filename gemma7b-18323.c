//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GORE_SOUNDS 10

typedef struct Goblin
{
    char name[20];
    int health;
    int attack_power;
    int defense_power;
} Goblin;

Goblin goblins[MAX_GORE_SOUNDS];

void init_goblins()
{
    for (int i = 0; i < MAX_GORE_SOUNDS; i++)
    {
        goblins[i].name[0] = '\0';
        goblins[i].health = 0;
        goblins[i].attack_power = 0;
        goblins[i].defense_power = 0;
    }
}

void populate_goblins()
{
    for (int i = 0; i < MAX_GORE_SOUNDS; i++)
    {
        goblins[i].name[0] = 'G' + i;
        goblins[i].health = 10 + i;
        goblins[i].attack_power = 5 + i;
        goblins[i].defense_power = 3 + i;
    }
}

void scare_the_goblins()
{
    for (int i = 0; i < MAX_GORE_SOUNDS; i++)
    {
        if (goblins[i].health > 0)
        {
            printf("%s is screaming in terror!\n", goblins[i].name);
            printf("The goblin's blood spills out from its wounds.\n");
            goblins[i].health = 0;
        }
    }
}

int main()
{
    init_goblins();
    populate_goblins();
    scare_the_goblins();

    return 0;
}