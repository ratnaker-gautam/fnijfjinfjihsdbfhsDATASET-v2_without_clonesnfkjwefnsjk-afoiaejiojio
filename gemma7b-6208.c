//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, room = 1;
    char name[20];

    printf("Please enter your name: ");
    scanf("%s", name);

    while (room)
    {
        switch (room)
        {
            case 1:
                printf("You are in a dark forest clearing. You hear rustling in the bushes.\n");
                printf("1. Follow the sound.\n");
                printf("2. Search the clearing.\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room = 2;
                        break;
                    case 2:
                        room = 3;
                        break;
                    default:
                        printf("Invalid choice.\n");
                        break;
                }
                break;

            case 2:
                printf("You are in a creepy cabin. The smell of burning wood and decay fills the air.\n");
                printf("1. Knock on the door.\n");
                printf("2. Search the area.\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room = 4;
                        break;
                    case 2:
                        room = 1;
                        break;
                    default:
                        printf("Invalid choice.\n");
                        break;
                }
                break;

            case 3:
                printf("You are in a tangled undergrowth. The thorns scratch your skin.\n");
                printf("1. Push through the undergrowth.\n");
                printf("2. Search for a path.\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room = 2;
                        break;
                    case 2:
                        room = 1;
                        break;
                    default:
                        printf("Invalid choice.\n");
                        break;
                }
                break;

            case 4:
                printf("You hear a scream and rush into the cabin. You find a woman being held captive by a man.\n");
                printf("1. Attack the man.\n");
                printf("2. Try to free the woman.\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room = 5;
                        break;
                    case 2:
                        room = 6;
                        break;
                    default:
                        printf("Invalid choice.\n");
                        break;
                }
                break;

            case 5:
                printf("You engage in a battle with the man. You defeat him and free the woman.\n");
                printf("You have successfully completed the adventure.\n");
                room = 0;
                break;

            case 6:
                printf("You try to free the woman, but she is too far gone. You can only watch as she is taken away.\n");
                printf("You have failed to complete the adventure.\n");
                room = 0;
                break;
        }
    }

    return 0;
}