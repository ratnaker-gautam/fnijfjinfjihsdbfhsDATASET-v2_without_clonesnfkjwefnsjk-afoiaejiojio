//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define SPEED 3
#define TURN_ANGLE 30

enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    STOP
};

void draw_vehicle(int x, int y, int dir)
{
    char vehicle[5][3] = {
        { '-', '-', '-' },
        { '-', '|', '-' },
        { '|', '|', '|' },
        { '-', '|', '-' },
        { '-', '-', '-' }
    };

    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            printf("%c", vehicle[i][j]);
        }
        printf("\n");
    }
}

void move_vehicle(int *x, int *y, int dir)
{
    switch (dir) {
        case UP:
            (*y)--;
            break;
        case DOWN:
            (*y)++;
            break;
        case LEFT:
            (*x)--;
            break;
        case RIGHT:
            (*x)++;
            break;
        case STOP:
            break;
    }
}

int main()
{
    srand(time(NULL));
    int x = 0, y = 0, dir = STOP;

    while (1) {
        system("clear");
        draw_vehicle(x, y, dir);
        printf("\nPress arrow keys to move the vehicle.\n");
        if (dir == STOP) {
            printf("Press's' to start or 'q' to quit.\n");
        }
        int ch = getchar();

        switch (ch) {
            case's':
                dir = STOP;
                break;
            case 'w':
                dir = UP;
                break;
            case 'a':
                dir = LEFT;
                break;
            case 'd':
                dir = RIGHT;
                break;
            case 'q':
                exit(0);
            default:
                break;
        }

        if (dir!= STOP) {
            move_vehicle(&x, &y, dir);
        }

        usleep(100000);
    }

    return 0;
}