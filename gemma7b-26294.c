//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: automated
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char name[20];
    printf("Enter your name: ");
    scanf("%s", name);

    int room = 1;
    int inventory[] = {0, 0, 0, 0, 0};

    while (room != 5)
    {
        switch (room)
        {
            case 1:
                printf("You are in a dark and dusty room. There is a door to the north and a chest in the east.\n");
                break;
            case 2:
                printf("You are in a spacious hall. There is a door to the south and a portal to the east.\n");
                break;
            case 3:
                printf("You are in a secret room. There is a door to the west and a trapdoor to the south.\n");
                break;
            case 4:
                printf("You are in a haunted room. There is a door to the east and a ghostly figure hovering in the air.\n");
                break;
            case 5:
                printf("You have won!");
                break;
        }

        int choice;
        printf("Enter your choice (n/s/e/w/q): ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                room++;
                break;
            case 2:
                inventory[0] = 1;
                room++;
                break;
            case 3:
                if (inventory[0] == 1)
                {
                    room = 5;
                }
                else
                {
                    printf("You need to have the key to unlock the trapdoor.\n");
                }
                break;
            case 4:
                room++;
                break;
            case 5:
                exit(0);
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}