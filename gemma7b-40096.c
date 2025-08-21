//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int room_num = 1;
    char direction = ' ';

    // Map of rooms
    int map[4][4] = {{1, 2, 0, 0},
                              {3, 0, 0, 0},
                              {0, 0, 0, 0},
                              {0, 0, 0, 0}};

    // Inventory
    char inventory[5] = {'a', 'b', 'c', 'd', 'e'};

    // Loop until the player wins or loses
    while (room_num != 4)
    {
        // Display the current room
        switch (room_num)
        {
            case 1:
                printf("You are in the first room.\n");
                break;
            case 2:
                printf("You are in the second room.\n");
                break;
            case 3:
                printf("You are in the third room.\n");
                break;
            case 4:
                printf("You have won!\n");
                break;
        }

        // Get the player's direction
        printf("Enter your direction (N, S, E, W): ");
        scanf("%c", &direction);

        // Move the player
        switch (direction)
        {
            case 'N':
                if (map[room_num - 1][0] != 0)
                    room_num--;
                break;
            case 'S':
                if (map[room_num + 1][0] != 0)
                    room_num++;
                break;
            case 'E':
                if (map[0][room_num + 1] != 0)
                    room_num++;
                break;
            case 'W':
                if (map[0][room_num - 1] != 0)
                    room_num--;
                break;
        }

        // Check if the player has won or lost
        if (room_num == 4)
            printf("You have won!\n");
        else if (room_num < 1 || room_num > 4)
            printf("You have lost.\n");
    }

    return 0;
}