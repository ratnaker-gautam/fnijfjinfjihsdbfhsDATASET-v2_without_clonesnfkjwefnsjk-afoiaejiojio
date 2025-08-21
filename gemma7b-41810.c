//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int room_num = 1;
    char direction;

    // Map of rooms
    char **map = (char**)malloc(5 * sizeof(char*));
    for(int i = 0; i < 5; i++)
    {
        map[i] = (char*)malloc(10 * sizeof(char));
    }

    // Initialize the map
    map[0][0] = 'A';
    map[0][1] = 'N';
    map[0][2] = '#';
    map[0][3] = '#';
    map[0][4] = '#';

    map[1][0] = '#';
    map[1][1] = 'S';
    map[1][2] = '#';
    map[1][3] = '#';
    map[1][4] = '#';

    map[2][0] = '#';
    map[2][1] = '#';
    map[2][2] = 'E';
    map[2][3] = '#';
    map[2][4] = '#';

    map[3][0] = '#';
    map[3][1] = '#';
    map[3][2] = '#';
    map[3][3] = 'T';
    map[3][4] = '#';

    map[4][0] = '#';
    map[4][1] = '#';
    map[4][2] = '#';
    map[4][3] = '#';
    map[4][4] = 'O';

    // Game loop
    while(room_num != 4)
    {
        // Display the room
        printf("You are in room %d.\n", room_num);
        printf("There is a %c in the room.\n", map[room_num - 1][0]);

        // Get the direction
        printf("Enter the direction you want to go (N, S, E, W): ");
        scanf("%c", &direction);

        // Move in the direction
        switch(direction)
        {
            case 'N':
                room_num++;
                break;
            case 'S':
                room_num--;
                break;
            case 'E':
                room_num++;
                break;
            case 'W':
                room_num--;
                break;
        }
    }

    // End of the game
    printf("You have reached the end of the dungeon!");

    // Free the memory
    for(int i = 0; i < 5; i++)
    {
        free(map[i]);
    }
    free(map);

    return 0;
}