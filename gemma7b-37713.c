//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10

#define PLAYER_SHIP_WIDTH 3
#define PLAYER_SHIP_HEIGHT 1

#define BULLET_WIDTH 2
#define BULLET_HEIGHT 1

#define invader_WIDTH 20
#define invader_HEIGHT 5

#define invader_SPEED 5

void draw_map()
{
    for(int r = 0; r < ROWS; r++)
    {
        for(int c = 0; c < COLS; c++)
        {
            printf("%c ", ' ');
        }
        printf("\n");
    }
}

void draw_player_ship()
{
    for(int r = PLAYER_SHIP_HEIGHT - 1; r >= 0; r--)
    {
        for(int c = PLAYER_SHIP_WIDTH - 1; c >= 0; c--)
        {
            printf("%c ", '*');
        }
        printf("\n");
    }
}

void draw_bullets()
{
    for(int b = 0; b < BULLET_HEIGHT; b++)
    {
        for(int a = 0; a < BULLET_WIDTH; a++)
        {
            printf("%c ", '.');
        }
        printf("\n");
    }
}

void draw_invaders()
{
    for(int r = 0; r < invader_HEIGHT; r++)
    {
        for(int c = 0; c < invader_WIDTH; c++)
        {
            printf("%c ", '#');
        }
        printf("\n");
    }
}

int main()
{
    draw_map();
    draw_player_ship();
    draw_bullets();
    draw_invaders();

    return 0;
}