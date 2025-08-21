//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    printf("Welcome to the Crystal Maze!\n");

    // Game setup
    int map[5][5] = {{0, 1, 1, 0, 0},
                            {0, 0, 1, 1, 0},
                            {1, 1, 0, 1, 1},
                            {0, 0, 0, 0, 0},
                            {0, 0, 0, 0, 0}};

    int x = 2, y = 2;
    int direction = 0; // 0 = north, 1 = east, 2 = south, 3 = west

    // Game loop
    while (!map[x][y] || direction == 3)
    {
        system("clear");
        draw_map(map, x, y);

        // Get user input
        int input = getchar();

        switch (input)
        {
            case 8: // North
                direction = 0;
                y--;
                break;
            case 2: // East
                direction = 1;
                x++;
                break;
            case 4: // South
                direction = 2;
                y++;
                break;
            case 6: // West
                direction = 3;
                x--;
                break;
            default:
                printf("Invalid input.\n");
                break;
        }

        // Check if the player has reached the end of the maze
        if (map[x][y] == 1)
        {
            printf("Congratulations! You have completed the Crystal Maze!\n");
            break;
        }
    }

    return 0;
}

void draw_map(int **map, int x, int y)
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (map[i][j] == 1)
            {
                printf("O ");
            }
            else if (x == j && y == i)
            {
                printf("X ");
            }
            else
            {
                printf("  ");
            }
        }

        printf("\n");
    }
}