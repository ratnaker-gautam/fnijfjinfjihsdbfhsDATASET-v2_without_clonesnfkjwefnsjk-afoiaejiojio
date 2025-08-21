//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost Ghost;

struct Ghost
{
    char name[20];
    int health;
    int strength;
    int speed;
    int location[2];
};

Ghost ghosts[MAX_GHOULS];

void initializeGhosts()
{
    for (int i = 0; i < MAX_GHOULS; i++)
    {
        ghosts[i].name[0] = '\0';
        ghosts[i].health = 100;
        ghosts[i].strength = 0;
        ghosts[i].speed = 0;
        ghosts[i].location[0] = -1;
        ghosts[i].location[1] = -1;
    }
}

void moveGhosts()
{
    for (int i = 0; i < MAX_GHOULS; i++)
    {
        if (ghosts[i].location[0] == -1 || ghosts[i].location[1] == -1)
        {
            ghosts[i].location[0] = rand() % 10;
            ghosts[i].location[1] = rand() % 10;
        }
        else
        {
            int dx = rand() % 2 - 1;
            int dy = rand() % 2 - 1;

            ghosts[i].location[0] += dx;
            ghosts[i].location[1] += dy;
        }
    }
}

void attackGhosts()
{
    for (int i = 0; i < MAX_GHOULS; i++)
    {
        if (ghosts[i].health > 0)
        {
            ghosts[i].health -= rand() % 10;
        }
    }
}

int main()
{
    initializeGhosts();

    for (int i = 0; i < 10; i++)
    {
        moveGhosts();
        attackGhosts();
    }

    return 0;
}