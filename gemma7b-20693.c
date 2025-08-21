//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    int x = 0, y = 0, z = 0, a = 0, b = 0, c = 0;
    char ch;

    printf("Enter 'start' to begin:\n");
    scanf("%s", ch);

    if (ch == 'start')
    {
        system("clear");

        printf("You are in a labyrinth. Use 'w', 'a', 's', 'd' to move. 'q' to quit.\n");

        while (1)
        {
            printf("Enter your move: ");
            scanf("%s", ch);

            switch (ch)
            {
                case 'w':
                    y++;
                    break;
                case 'a':
                    x--;
                    break;
                case 's':
                    y--;
                    break;
                case 'd':
                    x++;
                    break;
                case 'q':
                    exit(0);
                    break;
                default:
                    printf("Invalid move.\n");
                    break;
            }

            system("clear");
            printf("You are at (%d, %d).", x, y);

            if (x == a && y == b)
            {
                printf("You have reached the center of the labyrinth. Congratulations!\n");
                exit(0);
            }
        }
    }
    else
    {
        printf("Invalid input. Please try again.\n");
    }

    return 0;
}