//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    int choice, room = 1, inventory[] = {0, 0, 0}, item_num = 0;
    char name[20];
    printf("What is your name?\n");
    scanf("%s", name);

    while (room != 3)
    {
        switch (room)
        {
            case 1:
                printf("You are in the first room.\n");
                printf("You see a door to the east and a chest in the north.\n");
                printf("What do you want to do? (e/w/n/c)\n");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room = 2;
                        break;
                    case 2:
                        inventory[item_num] = 1;
                        item_num++;
                        break;
                    default:
                        printf("Invalid input.\n");
                }
                break;

            case 2:
                printf("You are in the second room.\n");
                printf("You see a door to the west and a bookshelf in the south.\n");
                printf("What do you want to do? (w/s/e/c)\n");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room = 1;
                        break;
                    case 2:
                        inventory[item_num] = 2;
                        item_num++;
                        break;
                    default:
                        printf("Invalid input.\n");
                }
                break;

            case 3:
                printf("You have reached the final room.\n");
                printf("You have won!\n");
                break;
        }
    }

    return 0;
}