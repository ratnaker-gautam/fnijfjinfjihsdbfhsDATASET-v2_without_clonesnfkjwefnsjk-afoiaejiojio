//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_TURN 90

char direction = 'f';
int speed = 0;
int turn = 0;

void move_vehicle()
{
    switch (direction)
    {
        case 'f':
            speed++;
            if (speed >= MAX_SPEED)
                speed = MAX_SPEED;
            break;
        case 'b':
            speed--;
            if (speed <= 0)
                speed = 0;
            break;
        case 'r':
            turn++;
            if (turn >= MAX_TURN)
                turn = MAX_TURN;
            break;
        case 'l':
            turn--;
            if (turn <= 0)
                turn = 0;
            break;
    }

    printf("Vehicle is moving: speed %d, turn %d, direction %c\n", speed, turn, direction);
}

int main()
{
    srand(time(NULL));

    while (1)
    {
        char input = getchar();

        switch (input)
        {
            case 'w':
                direction = 'f';
                move_vehicle();
                break;
            case 's':
                direction = 'b';
                move_vehicle();
                break;
            case 'a':
                direction = 'l';
                move_vehicle();
                break;
            case 'd':
                direction = 'r';
                move_vehicle();
                break;
            case 'q':
                exit(0);
                break;
        }
    }

    return 0;
}