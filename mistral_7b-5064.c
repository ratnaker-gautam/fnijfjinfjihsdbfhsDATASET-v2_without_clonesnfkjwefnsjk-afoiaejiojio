//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

void print_dungeon(int dungeon[ROWS][COLS])
{
    int i, j;

    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            if (dungeon[i][j] == 1)
                printf("#");
            else
                printf(".");
        }
        printf("\n");
    }
}

void generate_dungeon(int dungeon[ROWS][COLS])
{
    int i, j, walls;

    srand(time(NULL));

    for (i = 0; i < ROWS; i++)
        for (j = 0; j < COLS; j++)
            dungeon[i][j] = 0;

    walls = ROWS * COLS / 2;

    while (walls > 0)
    {
        i = rand() % ROWS;
        j = rand() % COLS;

        if (dungeon[i][j] == 0)
        {
            dungeon[i][j] = 1;
            walls--;
        }
    }
}

int main()
{
    int dungeon[ROWS][COLS];

    generate_dungeon(dungeon);
    print_dungeon(dungeon);

    return 0;
}