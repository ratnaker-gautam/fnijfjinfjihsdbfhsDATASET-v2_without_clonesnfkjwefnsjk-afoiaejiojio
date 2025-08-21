//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

void play_game(int current_room, int **map, int **inventory);

int main()
{
    int map[5][5] = {{1, 2, 0, 0, 0},
                           {3, 4, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0},
                           {0, 0, 0, 0, 0}};

    int inventory[10] = {0};

    play_game(0, &map, &inventory);

    return 0;
}

void play_game(int current_room, int **map, int **inventory)
{
    int next_room;

    printf("You are in room %d.\n", current_room);

    // Check if there is a door to the north
    if (map[current_room][0] != 0)
    {
        printf("There is a door to the north.\n");
        next_room = map[current_room][0];
        if (inventory[0] != 0)
        {
            printf("You can open the door.\n");
            current_room = next_room;
            play_game(current_room, map, inventory);
        }
    }

    // Check if there is a door to the south
    if (map[current_room][2] != 0)
    {
        printf("There is a door to the south.\n");
        next_room = map[current_room][2];
        if (inventory[0] != 0)
        {
            printf("You can open the door.\n");
            current_room = next_room;
            play_game(current_room, map, inventory);
        }
    }

    // Check if there is a door to the east
    if (map[current_room][1] != 0)
    {
        printf("There is a door to the east.\n");
        next_room = map[current_room][1];
        if (inventory[0] != 0)
        {
            printf("You can open the door.\n");
            current_room = next_room;
            play_game(current_room, map, inventory);
        }
    }

    // Check if there is a door to the west
    if (map[current_room][3] != 0)
    {
        printf("There is a door to the west.\n");
        next_room = map[current_room][3];
        if (inventory[0] != 0)
        {
            printf("You can open the door.\n");
            current_room = next_room;
            play_game(current_room, map, inventory);
        }
    }

    // If there are no doors, the player has reached the end of the game
    else
    {
        printf("You have reached the end of the game.\n");
    }
}