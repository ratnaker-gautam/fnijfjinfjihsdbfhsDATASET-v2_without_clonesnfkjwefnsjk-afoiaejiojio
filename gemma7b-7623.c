//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    time_t t;
    t = time(NULL);
    srand(t);

    int i, j, x, y, r, c;
    char ch;

    // Create a Haunted House
    int map[10][10] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 0, 0, 0, 0, 0},
    {0, 0, 1, 1, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Spook the House
    map[5][5] = 1;
    map[3][3] = 1;
    map[2][4] = 1;

    // Enter the Haunted House
    printf("You have entered the Haunted House.\n");

    // Move through the House
    printf("Please enter a direction (N, S, E, W): ");
    scanf("%c", &ch);

    // Check if the direction is valid
    if (ch == 'N' || ch == 'S' || ch == 'E' || ch == 'W')
    {
        // Move in the direction
        switch (ch)
        {
            case 'N':
                y = -1;
                break;
            case 'S':
                y = 1;
                break;
            case 'E':
                x = 1;
                break;
            case 'W':
                x = -1;
                break;
        }

        // Check if the move is valid
        if (map[y][x] == 1)
        {
            // You have encountered a ghost!
            printf("BOO!\n");
            exit(0);
        }

        // You have moved through the house
        printf("You have moved through the house.\n");
    }
    else
    {
        // Invalid direction
        printf("Invalid direction.\n");
    }

    // Exit the Haunted House
    printf("You have exited the Haunted House.\n");

    return 0;
}