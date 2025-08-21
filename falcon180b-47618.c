//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Define the tile types
#define TILE_WALL '#'
#define TILE_FLOOR '.'
#define TILE_DOOR '+'
#define TILE_ENEMY 'E'
#define TILE_PLAYER '@'
#define TILE_ITEM '*'

int main()
{
    srand(time(NULL));

    int map[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            map[i][j] = TILE_WALL;
        }
    }

    // Generate a room in the center of the map
    int roomX = rand() % (WIDTH / 2) + (WIDTH / 4);
    int roomY = rand() % (HEIGHT / 2) + (HEIGHT / 4);
    int roomWidth = rand() % (WIDTH / 2) + 3;
    int roomHeight = rand() % (HEIGHT / 2) + 3;

    for (int i = roomX - 1; i < roomX + roomWidth; i++)
    {
        for (int j = roomY - 1; j < roomY + roomHeight; j++)
        {
            map[j][i] = TILE_FLOOR;
        }
    }

    // Place a door on the left side of the room
    int doorX = roomX - 1;
    int doorY = roomY + rand() % roomHeight;
    map[doorY][doorX] = TILE_DOOR;

    // Place an enemy in the room
    int enemyX = roomX + rand() % roomWidth;
    int enemyY = roomY + rand() % roomHeight;
    map[enemyY][enemyX] = TILE_ENEMY;

    // Place an item in the room
    int itemX = roomX + rand() % roomWidth;
    int itemY = roomY + rand() % roomHeight;
    map[itemY][itemX] = TILE_ITEM;

    // Place the player in the room
    int playerX = roomX + rand() % roomWidth;
    int playerY = roomY + rand() % roomHeight;
    map[playerY][playerX] = TILE_PLAYER;

    // Display the map
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }

    return 0;
}