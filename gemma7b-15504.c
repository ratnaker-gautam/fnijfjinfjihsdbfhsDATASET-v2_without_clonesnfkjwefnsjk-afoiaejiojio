//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, inventory[] = {0, 0, 0}, room = 1;
    char name[20];
    printf("Welcome to the Enchanted Forest, %s. You wake up in a mysterious forest clearing.\n", name);

    while (room)
    {
        system("clear");
        switch (room)
        {
            case 1:
                printf("You are in the Clearing. You see a crumbling tower and a glowing mushroom.\n");
                printf("What do you want to do? (1) Travel to the tower, (2) Examine the mushroom, (3) Search the clearing:\n");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room = 2;
                        break;
                    case 2:
                        inventory[0] = 1;
                        printf("You have picked up the glowing mushroom.\n");
                        break;
                    case 3:
                        printf("You find a hidden path leading deeper into the forest.\n");
                        room = 3;
                        break;
                    default:
                        printf("Invalid input.\n");
                        break;
                }
                break;

            case 2:
                printf("You are in the Tower. You see a hidden doorway.\n");
                printf("What do you want to do? (1) Enter the doorway, (2) Examine the tower, (3) Return to the clearing:\n");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room = 3;
                        break;
                    case 2:
                        printf("You find a secret message hidden inside the tower.\n");
                        break;
                    case 3:
                        room = 1;
                        break;
                    default:
                        printf("Invalid input.\n");
                        break;
                }
                break;

            case 3:
                printf("You are in the Forest. You see a glowing portal.\n");
                printf("What do you want to do? (1) Enter the portal, (2) Examine the forest, (3) Return to the clearing:\n");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        printf("You have traveled through the portal and have won the game!\n");
                        room = 0;
                        break;
                    case 2:
                        printf("You find a hidden treasure in the forest.\n");
                        break;
                    case 3:
                        room = 1;
                        break;
                    default:
                        printf("Invalid input.\n");
                        break;
                }
                break;
        }
    }

    return 0;
}