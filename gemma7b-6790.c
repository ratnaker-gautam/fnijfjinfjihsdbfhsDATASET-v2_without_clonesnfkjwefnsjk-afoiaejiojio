//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20

#define LEFT 0
#define RIGHT 49

void draw_invaders(int x, int y)
{
    printf(" ");
    for (int i = 0; i < x; i++)
    {
        printf("%c ", ' ');
    }
    printf("%c ", '*');
    for (int i = x; i < WIDTH; i++)
    {
        printf("%c ", ' ');
    }
    printf("\n");
}

void move_invaders(int direction)
{
    switch (direction)
    {
        case LEFT:
            printf("Moving left...\n");
            break;
        case RIGHT:
            printf("Moving right...\n");
            break;
    }
}

int main()
{
    int x = 0;
    int y = 0;
    char direction = ' ';

    system("clear");

    while (1)
    {
        draw_invaders(x, y);
        move_invaders(direction);

        printf("Press left/right to move, space to shoot, or q to quit: ");
        scanf("%c", &direction);

        switch (direction)
        {
            case 'a':
                direction = LEFT;
                break;
            case 'd':
                direction = RIGHT;
                break;
            case ' ':
                printf("Boom! You shot an invader!\n");
                x = -1;
                break;
            case 'q':
                printf("Thank you for playing!\n");
                exit(0);
            default:
                printf("Invalid input.\n");
                break;
        }

        if (x == LEFT || x == RIGHT)
        {
            y++;
        }
    }

    return 0;
}