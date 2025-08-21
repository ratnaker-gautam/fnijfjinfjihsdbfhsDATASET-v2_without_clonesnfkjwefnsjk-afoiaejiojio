//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    char name[20];
    printf("What is your name?\n");
    scanf("%s", name);

    int room_num = 1;
    char **room_descriptions = malloc(room_num * sizeof(char *));
    room_descriptions[0] = "You are in a dark and dusty attic. There is a single bed in the room and a few boxes.\n";
    room_descriptions[1] = "You are in a cozy living room. There is a sofa, a coffee table, and a bookshelf.\n";

    char **inventory = malloc(10 * sizeof(char *));
    inventory[0] = "A rusty sword";
    inventory[1] = "A broken lantern";
    inventory[2] = "A few coins";

    int game_over = 0;
    while (!game_over)
    {
        printf("%s", room_descriptions[room_num - 1]);

        char command[20];
        printf("What do you want to do? (e.g. go north, go south, pick up item)\n");
        scanf("%s", command);

        if (strcmp(command, "go north") == 0)
        {
            room_num++;
        }
        else if (strcmp(command, "go south") == 0)
        {
            room_num--;
        }
        else if (strcmp(command, "pick up item") == 0)
        {
            char item_name[20];
            printf("What item do you want to pick up?\n");
            scanf("%s", item_name);

            for (int i = 0; i < 10; i++)
            {
                if (strcmp(item_name, inventory[i]) == 0)
                {
                    inventory[i] = NULL;
                    printf("You picked up the %s.\n", item_name);
                    break;
                }
            }
        }
        else
        {
            printf("Invalid command.\n");
        }

        if (room_num > 1 && room_num < 3)
        {
            game_over = 1;
            printf("You have won!\n");
        }
    }

    free(room_descriptions);
    free(inventory);

    return 0;
}