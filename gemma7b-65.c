//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    int x, y, z, r, a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q, s, t, u, v, w, x1, y1, z1, z2, space_ship_x, space_ship_y, space_ship_z;
    char name[20], message[200];

    printf("Greetings, traveler!\nPlease enter your name:");
    scanf("%s", name);

    printf("Welcome aboard the Galactic Explorer, %s!\n", name);

    space_ship_x = 10;
    space_ship_y = 10;
    space_ship_z = 10;

    printf("Your ship is currently located at coordinates (%d, %d, %d).\n", space_ship_x, space_ship_y, space_ship_z);

    printf("Would you like to explore the galaxy? (Y/N): ");
    scanf("%c", &a);

    if (a == 'Y')
    {
        printf("Enter the direction you want to travel (N, S, E, W): ");
        scanf("%s", message);

        r = rand() % 10;
        s = rand() % 10;

        if (strcmp(message, "North") == 0)
        {
            space_ship_y++;
            printf("You traveled North. Your new coordinates are (%d, %d, %d).\n", space_ship_x, space_ship_y, space_ship_z);
        }
        else if (strcmp(message, "South") == 0)
        {
            space_ship_y--;
            printf("You traveled South. Your new coordinates are (%d, %d, %d).\n", space_ship_x, space_ship_y, space_ship_z);
        }
        else if (strcmp(message, "East") == 0)
        {
            space_ship_x++;
            printf("You traveled East. Your new coordinates are (%d, %d, %d).\n", space_ship_x, space_ship_y, space_ship_z);
        }
        else if (strcmp(message, "West") == 0)
        {
            space_ship_x--;
            printf("You traveled West. Your new coordinates are (%d, %d, %d).\n", space_ship_x, space_ship_y, space_ship_z);
        }
    }
    else
    {
        printf("Thank you for your journey, %s. May the stars be with you.\n", name);
    }

    return 0;
}