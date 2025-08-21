//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void wander_hallway(int, int);
void encounter_ghosts(int);
void explore_dining_hall(int);

int main()
{

    srand(time(NULL));

    int choice = rand() % 3;

    switch (choice)
    {
        case 0:
            wander_hallway(0, 1);
            break;
        case 1:
            encounter_ghosts(2);
            break;
        case 2:
            explore_dining_hall(3);
            break;
    }

    return 0;
}

void wander_hallway(int room_num, int direction)
{

    printf("You find yourself in a long, dimly lit hallway. The smell of decaying roses and burning incense fills your senses.\n");

    if (direction == 1)
    {
        printf("You walk towards the end of the hallway, where you encounter a ghostly figure.\n");
        encounter_ghosts(room_num);
    }
    else
    {
        printf("You turn around and walk back towards the beginning of the hallway.\n");
    }
}

void encounter_ghosts(int room_num)
{

    printf("A cold wind whips through the halls, carrying with it the scent of blood and decay. You hear footsteps echoing through the hallway, and a ghostly voice whispers your name.\n");

    switch (room_num)
    {
        case 0:
            printf("A ghostly figure in a tattered gown and decaying mask appears before you. It is the ghost of a young woman who was murdered in the house.\n");
            break;
        case 1:
            printf("Two ghostly figures, one male and one female, appear before you. They are the ghosts of former residents of the house who were driven mad by their experiences.\n");
            break;
        case 2:
            printf("A ghostly figure in a bloodstained dress and a wicked smile appears before you. It is the ghost of a serial killer who once lived in the house.\n");
            break;
    }

    printf("What do you do?");
    int answer = getchar();

    if (answer == 'f')
    {
        printf("You flee in terror, running down the hallway.\n");
    }
    else
    {
        printf("You attempt to confront the ghostly figure, but it disappears into thin air.\n");
    }
}

void explore_dining_hall(int room_num)
{

    printf("You find yourself in a grand dining hall. The walls are adorned with portraits of former residents, and the tables are set for a feast that will never be. You hear the sound of a clock ticking, and a ghostly voice whispers your name.\n");

    switch (room_num)
    {
        case 0:
            printf("The ghostly voice is the voice of a chef who once cooked in the hall. He offers you a ghostly meal, but you refuse to eat.\n");
            break;
        case 1:
            printf("The ghostly voice is the voice of a former resident who was driven mad by the ghosts. He begs you to help him escape the house.\n");
            break;
        case 2:
            printf("The ghostly voice is the voice of a serial killer. He threatens you, but you escape unharmed.\n");
            break;
    }

    printf("What do you do?");
    int answer = getchar();

    if (answer == 'f')
    {
        printf("You flee in terror, running out of the dining hall.\n");
    }
    else
    {
        printf("You attempt to confront the ghostly figure, but it disappears into thin air.\n");
    }
}