//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define MAX_GHOSTS 10

typedef struct Ghost
{
    char name[20];
    int room_num;
    int cause_of_death;
    int is_active;
} Ghost;

Ghost ghosts[MAX_GHOSTS];

void initializeGhosts()
{
    for (int i = 0; i < MAX_GHOSTS; i++)
    {
        ghosts[i].is_active = 0;
    }
}

void activateGhost(char *name)
{
    for (int i = 0; i < MAX_GHOSTS; i++)
    {
        if (strcmp(ghosts[i].name, name) == 0)
        {
            ghosts[i].is_active = 1;
        }
    }
}

void detectGhosts()
{
    for (int i = 0; i < MAX_GHOSTS; i++)
    {
        if (ghosts[i].is_active)
        {
            printf("Ghost name: %s\n", ghosts[i].name);
            printf("Room number: %d\n", ghosts[i].room_num);
            printf("Cause of death: %d\n", ghosts[i].cause_of_death);
            printf("------------------------\n");
        }
    }
}

int main()
{
    initializeGhosts();
    activateGhost("Mr. Bartholomew");
    activateGhost("Mrs. Jenkins");
    detectGhosts();

    return 0;
}