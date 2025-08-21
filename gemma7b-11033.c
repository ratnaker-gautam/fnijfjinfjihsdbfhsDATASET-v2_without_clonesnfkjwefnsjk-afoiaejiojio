//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char name[20];
    printf("Please enter your name: ");
    scanf("%s", name);

    printf("Welcome, %s, to the post-apocalyptic wasteland of Ashbury.\n", name);

    int location = 1;
    char direction;

    // Map of Ashbury
    char **map = (char**)malloc(5 * sizeof(char*));
    for(int i = 0; i < 5; i++)
    {
        map[i] = (char*)malloc(10 * sizeof(char));
    }

    map[0][0] = 'H';
    map[0][1] = 'O';
    map[0][2] = 'R';
    map[1][0] = 'A';
    map[1][1] = 'C';
    map[1][2] = 'T';
    map[2][0] = 'R';
    map[2][1] = 'E';
    map[2][2] = 'S';
    map[3][0] = 'N';
    map[3][1] = 'A';
    map[3][2] = 'L';
    map[4][0] = 'S';
    map[4][1] = 'T';
    map[4][2] = 'A';

    while(location != 4)
    {
        printf("You are currently at location (%d, %d). Please enter the direction you want to go (N, S, E, W): ", location, location);
        scanf("%c", &direction);

        switch(direction)
        {
            case 'N':
                location++;
                break;
            case 'S':
                location--;
                break;
            case 'E':
                location++;
                break;
            case 'W':
                location--;
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        if(map[location][0] == 'S')
        {
            printf("You have reached the South Gate.\n");
            location = 4;
        }
    }

    printf("Thank you for playing, %s. May the wasteland be ever in your favor.\n", name);

    free(map);
    return 0;
}