//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice, room_num = 1, inventory[] = {0, 0, 0};
    char name[20];
    printf("Please enter your name: ");
    scanf("%s", name);

    while (room_num != 5)
    {
        switch (room_num)
        {
            case 1:
                printf("You are in the lobby.\n");
                printf("You see a door to the north and a door to the east.\n");
                printf("What do you want to do? (n/e): ");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room_num = 2;
                        break;
                    case 2:
                        inventory[0] = 1;
                        room_num = 3;
                        break;
                }
                break;

            case 2:
                printf("You are in the dining hall.\n");
                printf("You see a door to the south and a door to the west.\n");
                printf("What do you want to do? (s/w): ");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room_num = 1;
                        break;
                    case 2:
                        inventory[1] = 1;
                        room_num = 4;
                        break;
                }
                break;

            case 3:
                printf("You are in the library.\n");
                printf("You see a door to the east and a door to the north.\n");
                printf("What do you want to do? (e/n): ");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room_num = 2;
                        break;
                    case 2:
                        inventory[2] = 1;
                        room_num = 5;
                        break;
                }
                break;

            case 4:
                printf("You are in the bedroom.\n");
                printf("You see a door to the west and a door to the south.\n");
                printf("What do you want to do? (w/s): ");
                scanf("%d", &choice);

                switch (choice)
                {
                    case 1:
                        room_num = 3;
                        break;
                    case 2:
                        printf("You have already taken everything you need.\n");
                        room_num = 1;
                        break;
                }
                break;

            case 5:
                printf("You have reached the exit.\n");
                printf("Congratulations, %s! You have completed the game.\n", name);
                break;
        }
    }

    return 0;
}