//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

void fight(int att, int def)
{
    int damage = att - def;
    if (damage > 0)
    {
        printf("You dealt %d damage to the enemy.\n", damage);
    }
    else
    {
        printf("Your attack was blocked.\n");
    }
}

void explore(int x, int y)
{
    printf("You are at (%d, %d). What would you like to do? ", x, y);
    char command;
    scanf(" %c", &command);

    switch (command)
    {
        case 'f':
            fight(10, 5);
            break;
        case 'm':
            move(x, y - 1);
            break;
        case 'r':
            move(x + 1, y);
            break;
        case 'u':
            move(x, y + 1);
            break;
        default:
            printf("Invalid command.\n");
            break;
    }
}

void move(int x, int y)
{
    if (x < 0 || x >= 10 || y < 0 || y >= 10)
    {
        printf("You have exceeded the bounds of the map.\n");
    }
    else
    {
        printf("You moved to (%d, %d).", x, y);
        explore(x, y);
    }
}

int main()
{
    move(0, 0);
    return 0;
}